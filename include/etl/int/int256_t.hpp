#pragma once
#ifndef ETL___INT___INT256_HPP
#define ETL___INT___INT256_HPP

#include <algorithm>
#include <array>
#include <compare>
#include <cstdint>
#include <limits>
#include <ostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>

namespace etl
{
    class int256_t
    {
    private:
        using word_type = __uint128_t;

        struct parts
        {
            word_type upper;
            word_type lower;
        };

        static constexpr word_type word_max = ~word_type{0};
        static constexpr word_type sign_bit = word_type{1} << 127;

        word_type upper;
        word_type lower;

        constexpr explicit int256_t(parts value) noexcept
            : upper(value.upper), lower(value.lower)
        {
        }

        [[nodiscard]] constexpr parts raw_parts() const noexcept
        {
            return {upper, lower};
        }

        [[nodiscard]] constexpr bool is_negative() const noexcept
        {
            return (upper & sign_bit) != 0;
        }

        [[nodiscard]] static constexpr bool is_zero(parts value) noexcept
        {
            return value.upper == 0 && value.lower == 0;
        }

        [[nodiscard]] static constexpr int compare(parts lhs, parts rhs) noexcept
        {
            if (lhs.upper != rhs.upper)
                return lhs.upper < rhs.upper ? -1 : 1;
            if (lhs.lower != rhs.lower)
                return lhs.lower < rhs.lower ? -1 : 1;
            return 0;
        }

        [[nodiscard]] static constexpr parts add_parts(parts lhs, parts rhs, bool &overflow) noexcept
        {
            const word_type result_lower = lhs.lower + rhs.lower;
            const word_type carry = result_lower < lhs.lower ? 1 : 0;
            const word_type upper_sum = lhs.upper + rhs.upper;
            const bool upper_overflow = upper_sum < lhs.upper;
            const word_type result_upper = upper_sum + carry;
            overflow = upper_overflow || result_upper < upper_sum;
            return {result_upper, result_lower};
        }

        [[nodiscard]] static constexpr parts subtract_parts(parts lhs, parts rhs) noexcept
        {
            const word_type borrow = lhs.lower < rhs.lower ? 1 : 0;
            return {lhs.upper - rhs.upper - borrow, lhs.lower - rhs.lower};
        }

        [[nodiscard]] static constexpr parts negate_parts(parts value) noexcept
        {
            const word_type result_lower = ~value.lower + 1;
            return {~value.upper + (result_lower == 0 ? 1 : 0), result_lower};
        }

        [[nodiscard]] constexpr parts magnitude() const noexcept
        {
            const parts value = raw_parts();
            return is_negative() ? negate_parts(value) : value;
        }

        [[nodiscard]] static constexpr parts magnitude_limit(bool negative) noexcept
        {
            return negative ? parts{sign_bit, 0} : parts{sign_bit - 1, word_max};
        }

        [[nodiscard]] static int256_t from_magnitude(parts value, bool negative)
        {
            if (compare(value, magnitude_limit(negative)) > 0)
                throw std::overflow_error("int256_t arithmetic overflow");
            return int256_t(negative && !is_zero(value) ? negate_parts(value) : value);
        }

        [[nodiscard]] static constexpr parts shift_right_parts(parts value) noexcept
        {
            return {(value.upper >> 1), (value.lower >> 1) | (value.upper << 127)};
        }

        [[nodiscard]] static constexpr bool shift_left_parts(parts &value) noexcept
        {
            const bool overflow = (value.upper >> 127) != 0;
            value.upper = (value.upper << 1) | (value.lower >> 127);
            value.lower <<= 1;
            return overflow;
        }

        [[nodiscard]] static constexpr bool get_bit(parts value, unsigned int bit) noexcept
        {
            return bit < 128 ? ((value.lower >> bit) & 1) != 0
                             : ((value.upper >> (bit - 128)) & 1) != 0;
        }

        static constexpr void set_bit(parts &value, unsigned int bit) noexcept
        {
            if (bit < 128)
                value.lower |= word_type{1} << bit;
            else
                value.upper |= word_type{1} << (bit - 128);
        }

        [[nodiscard]] static constexpr parts divide_parts(parts dividend, parts divisor, parts &remainder) noexcept
        {
            parts quotient{0, 0};
            remainder = {0, 0};
            for (int bit = 255; bit >= 0; --bit)
            {
                (void)shift_left_parts(remainder);
                remainder.lower |= get_bit(dividend, static_cast<unsigned int>(bit)) ? 1 : 0;
                if (compare(remainder, divisor) >= 0)
                {
                    remainder = subtract_parts(remainder, divisor);
                    set_bit(quotient, static_cast<unsigned int>(bit));
                }
            }
            return quotient;
        }

        [[nodiscard]] static constexpr parts shift_right_magnitude(parts value, unsigned int count) noexcept
        {
            while (count-- != 0)
                value = shift_right_parts(value);
            return value;
        }

        [[nodiscard]] static parts parse(std::string_view text)
        {
            if (text.empty())
                throw std::invalid_argument("int256_t cannot be constructed from an empty string");

            bool negative = false;
            std::size_t position = 0;
            if (text.front() == '+' || text.front() == '-')
            {
                negative = text.front() == '-';
                position = 1;
            }
            if (position == text.size())
                throw std::invalid_argument("int256_t requires at least one decimal digit");

            int256_t result;
            for (; position < text.size(); ++position)
            {
                const char character = text[position];
                if (character < '0' || character > '9')
                    throw std::invalid_argument("int256_t string contains a non-decimal digit");
                result *= int256_t(10);
                const int256_t digit(character - '0');
                if (negative)
                    result -= digit;
                else
                    result += digit;
            }
            return result.raw_parts();
        }

    public:
        constexpr int256_t() noexcept : upper(0), lower(0) {}

        template <typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
        constexpr int256_t(T value) noexcept
            : upper(0), lower(static_cast<word_type>(value))
        {
            if constexpr (std::is_signed_v<T>)
                if (value < 0)
                    upper = word_max;
        }

        explicit int256_t(std::string_view value) : upper(0), lower(0)
        {
            const parts parsed = parse(value);
            upper = parsed.upper;
            lower = parsed.lower;
        }

        [[nodiscard]] static constexpr int256_t min() noexcept
        {
            return int256_t(parts{sign_bit, 0});
        }

        [[nodiscard]] static constexpr int256_t max() noexcept
        {
            return int256_t(parts{sign_bit - 1, word_max});
        }

        [[nodiscard]] constexpr bool is_zero() const noexcept
        {
            return upper == 0 && lower == 0;
        }

        [[nodiscard]] constexpr bool is_negative_value() const noexcept
        {
            return is_negative();
        }

        [[nodiscard]] constexpr word_type get_upper_part() const noexcept { return upper; }
        [[nodiscard]] constexpr word_type get_lower_part() const noexcept { return lower; }

        [[nodiscard]] std::string to_string() const
        {
            parts value = magnitude();
            if (is_zero(value))
                return "0";

            std::array<std::uint64_t, 4> limbs{
                static_cast<std::uint64_t>(value.lower),
                static_cast<std::uint64_t>(value.lower >> 64),
                static_cast<std::uint64_t>(value.upper),
                static_cast<std::uint64_t>(value.upper >> 64)};
            std::string result;
            while (limbs[0] != 0 || limbs[1] != 0 || limbs[2] != 0 || limbs[3] != 0)
            {
                std::uint64_t remainder = 0;
                for (std::size_t index = limbs.size(); index-- > 0;)
                {
                    const word_type current = (static_cast<word_type>(remainder) << 64) | limbs[index];
                    limbs[index] = static_cast<std::uint64_t>(current / 10);
                    remainder = static_cast<std::uint64_t>(current % 10);
                }
                result.push_back(static_cast<char>('0' + remainder));
            }
            if (is_negative())
                result.push_back('-');
            std::reverse(result.begin(), result.end());
            return result;
        }

        [[nodiscard]] long long get_long_long() const
        {
            const parts value = magnitude();
            const auto max_value = static_cast<word_type>(std::numeric_limits<long long>::max());
            if (value.upper != 0 || value.lower > max_value + (is_negative() ? 1 : 0))
                throw std::overflow_error("int256_t value does not fit in long long");
            if (is_negative() && value.lower == max_value + 1)
                return std::numeric_limits<long long>::min();
            const long long converted = static_cast<long long>(value.lower);
            return is_negative() ? -converted : converted;
        }

        [[nodiscard]] int get_int() const
        {
            const long long value = get_long_long();
            if (value < std::numeric_limits<int>::min() || value > std::numeric_limits<int>::max())
                throw std::overflow_error("int256_t value does not fit in int");
            return static_cast<int>(value);
        }

        [[nodiscard]] long get_long() const
        {
            const long long value = get_long_long();
            if (value < std::numeric_limits<long>::min() || value > std::numeric_limits<long>::max())
                throw std::overflow_error("int256_t value does not fit in long");
            return static_cast<long>(value);
        }

        constexpr int256_t &operator+=(const int256_t &rhs)
        {
            const bool lhs_negative = is_negative();
            const bool rhs_negative = rhs.is_negative();
            bool carry = false;
            const parts result = add_parts(raw_parts(), rhs.raw_parts(), carry);
            const bool result_negative = (result.upper & sign_bit) != 0;
            if (lhs_negative == rhs_negative && result_negative != lhs_negative)
                throw std::overflow_error("int256_t addition overflow");
            upper = result.upper;
            lower = result.lower;
            return *this;
        }

        constexpr int256_t &operator-=(const int256_t &rhs)
        {
            const bool lhs_negative = is_negative();
            const bool rhs_negative = rhs.is_negative();
            const parts result = subtract_parts(raw_parts(), rhs.raw_parts());
            const bool result_negative = (result.upper & sign_bit) != 0;
            if (lhs_negative != rhs_negative && result_negative != lhs_negative)
                throw std::overflow_error("int256_t subtraction overflow");
            upper = result.upper;
            lower = result.lower;
            return *this;
        }

        int256_t &operator*=(const int256_t &rhs)
        {
            const bool result_negative = is_negative() != rhs.is_negative();
            parts multiplicand = magnitude();
            parts multiplier = rhs.magnitude();
            parts result{0, 0};

            while (!is_zero(multiplier))
            {
                if ((multiplier.lower & 1) != 0)
                {
                    bool overflow = false;
                    result = add_parts(result, multiplicand, overflow);
                    if (overflow)
                        throw std::overflow_error("int256_t multiplication overflow");
                }
                multiplier = shift_right_parts(multiplier);
                if (!is_zero(multiplier) && shift_left_parts(multiplicand))
                    throw std::overflow_error("int256_t multiplication overflow");
            }

            *this = from_magnitude(result, result_negative);
            return *this;
        }

        int256_t &operator/=(const int256_t &rhs)
        {
            if (rhs.is_zero())
                throw std::domain_error("int256_t division by zero");
            const bool result_negative = is_negative() != rhs.is_negative();
            parts remainder{};
            const parts quotient = divide_parts(magnitude(), rhs.magnitude(), remainder);
            *this = from_magnitude(quotient, result_negative);
            return *this;
        }

        int256_t &operator%=(const int256_t &rhs)
        {
            if (rhs.is_zero())
                throw std::domain_error("int256_t remainder by zero");
            const bool result_negative = is_negative();
            parts remainder{};
            (void)divide_parts(magnitude(), rhs.magnitude(), remainder);
            *this = from_magnitude(remainder, result_negative);
            return *this;
        }

        constexpr int256_t &operator&=(const int256_t &rhs) noexcept
        {
            upper &= rhs.upper;
            lower &= rhs.lower;
            return *this;
        }

        constexpr int256_t &operator|=(const int256_t &rhs) noexcept
        {
            upper |= rhs.upper;
            lower |= rhs.lower;
            return *this;
        }

        constexpr int256_t &operator^=(const int256_t &rhs) noexcept
        {
            upper ^= rhs.upper;
            lower ^= rhs.lower;
            return *this;
        }

        constexpr int256_t &operator<<=(unsigned int count)
        {
            const bool negative = is_negative();
            const parts value = magnitude();
            if (count >= 256)
            {
                if (!is_zero(value))
                    throw std::overflow_error("int256_t left shift overflow");
                return *this;
            }

            if (compare(value, shift_right_magnitude(magnitude_limit(negative), count)) > 0)
                throw std::overflow_error("int256_t left shift overflow");
            parts shifted = value;
            while (count-- != 0)
                (void)shift_left_parts(shifted);
            *this = from_magnitude(shifted, negative);
            return *this;
        }

        constexpr int256_t &operator>>=(unsigned int count) noexcept
        {
            if (count >= 256)
            {
                upper = is_negative() ? word_max : 0;
                lower = is_negative() ? word_max : 0;
                return *this;
            }
            while (count-- != 0)
            {
                lower = (lower >> 1) | (upper << 127);
                upper = (upper >> 1) | (is_negative() ? sign_bit : 0);
            }
            return *this;
        }

        constexpr int256_t &operator++() { return *this += 1; }
        constexpr int256_t operator++(int)
        {
            int256_t previous = *this;
            ++*this;
            return previous;
        }

        constexpr int256_t &operator--() { return *this -= 1; }
        constexpr int256_t operator--(int)
        {
            int256_t previous = *this;
            --*this;
            return previous;
        }

        [[nodiscard]] constexpr int256_t operator+() const noexcept { return *this; }

        [[nodiscard]] int256_t operator-() const
        {
            if (raw_parts().upper == sign_bit && raw_parts().lower == 0)
                throw std::overflow_error("int256_t negation overflow");
            return int256_t(negate_parts(raw_parts()));
        }

        [[nodiscard]] constexpr int256_t operator~() const noexcept
        {
            return int256_t(parts{~upper, ~lower});
        }

        friend constexpr int256_t operator+(int256_t lhs, const int256_t &rhs) { return lhs += rhs; }
        friend constexpr int256_t operator-(int256_t lhs, const int256_t &rhs) { return lhs -= rhs; }
        friend int256_t operator*(int256_t lhs, const int256_t &rhs) { return lhs *= rhs; }
        friend int256_t operator/(int256_t lhs, const int256_t &rhs) { return lhs /= rhs; }
        friend int256_t operator%(int256_t lhs, const int256_t &rhs) { return lhs %= rhs; }
        friend constexpr int256_t operator&(int256_t lhs, const int256_t &rhs) noexcept { return lhs &= rhs; }
        friend constexpr int256_t operator|(int256_t lhs, const int256_t &rhs) noexcept { return lhs |= rhs; }
        friend constexpr int256_t operator^(int256_t lhs, const int256_t &rhs) noexcept { return lhs ^= rhs; }
        friend constexpr int256_t operator<<(int256_t lhs, unsigned int count) { return lhs <<= count; }
        friend constexpr int256_t operator>>(int256_t lhs, unsigned int count) noexcept { return lhs >>= count; }

        friend constexpr bool operator==(const int256_t &lhs, const int256_t &rhs) noexcept
        {
            return lhs.upper == rhs.upper && lhs.lower == rhs.lower;
        }

        friend constexpr std::strong_ordering operator<=>(const int256_t &lhs, const int256_t &rhs) noexcept
        {
            const bool lhs_negative = lhs.is_negative();
            const bool rhs_negative = rhs.is_negative();
            if (lhs_negative != rhs_negative)
                return lhs_negative ? std::strong_ordering::less : std::strong_ordering::greater;
            const int order = compare(lhs.raw_parts(), rhs.raw_parts());
            if (order == 0)
                return std::strong_ordering::equal;
            return order < 0 ? std::strong_ordering::less : std::strong_ordering::greater;
        }

        friend std::ostream &operator<<(std::ostream &stream, const int256_t &value)
        {
            return stream << value.to_string();
        }
    };
}

#endif // ETL___INT___INT256_HPP
