#pragma once
#ifndef ETL___INT___UINT256_HPP
#define ETL___INT___UINT256_HPP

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
    class uint256_t
    {
    private:
        using word_type = __uint128_t;

        struct parts
        {
            word_type upper;
            word_type lower;
        };

        static constexpr word_type word_max = ~word_type{0};
        word_type upper;
        word_type lower;

        constexpr explicit uint256_t(parts value) noexcept
            : upper(value.upper), lower(value.lower)
        {
        }

        [[nodiscard]] constexpr parts raw_parts() const noexcept
        {
            return {upper, lower};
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

        [[nodiscard]] static constexpr parts shift_right_parts(parts value) noexcept
        {
            return {value.upper >> 1, (value.lower >> 1) | (value.upper << 127)};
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

        [[nodiscard]] static constexpr parts shift_right_parts(parts value, unsigned int count) noexcept
        {
            while (count-- != 0)
                value = shift_right_parts(value);
            return value;
        }

        [[nodiscard]] static parts parse(std::string_view text)
        {
            if (text.empty())
                throw std::invalid_argument("uint256_t cannot be constructed from an empty string");

            std::size_t position = text.front() == '+' ? 1 : 0;
            if (position == text.size())
                throw std::invalid_argument("uint256_t requires at least one decimal digit");
            if (text.front() == '-')
                throw std::invalid_argument("uint256_t cannot represent a negative value");

            uint256_t result;
            for (; position < text.size(); ++position)
            {
                const char character = text[position];
                if (character < '0' || character > '9')
                    throw std::invalid_argument("uint256_t string contains a non-decimal digit");
                result *= uint256_t(10);
                result += uint256_t(character - '0');
            }
            return result.raw_parts();
        }

    public:
        constexpr uint256_t() noexcept : upper(0), lower(0) {}

        template <typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
        constexpr uint256_t(T value) : upper(0), lower(0)
        {
            if constexpr (std::is_signed_v<T>)
            {
                if (value < 0)
                    throw std::underflow_error("uint256_t cannot be constructed from a negative value");
            }
            lower = static_cast<word_type>(value);
        }

        explicit uint256_t(std::string_view value) : upper(0), lower(0)
        {
            const parts parsed = parse(value);
            upper = parsed.upper;
            lower = parsed.lower;
        }

        [[nodiscard]] static constexpr uint256_t min() noexcept
        {
            return uint256_t(parts{0, 0});
        }

        [[nodiscard]] static constexpr uint256_t max() noexcept
        {
            return uint256_t(parts{word_max, word_max});
        }

        [[nodiscard]] constexpr bool is_zero() const noexcept
        {
            return upper == 0 && lower == 0;
        }

        [[nodiscard]] constexpr word_type get_upper_part() const noexcept { return upper; }
        [[nodiscard]] constexpr word_type get_lower_part() const noexcept { return lower; }

        [[nodiscard]] std::string to_string() const
        {
            parts value = raw_parts();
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
            std::reverse(result.begin(), result.end());
            return result;
        }

        [[nodiscard]] long long get_long_long() const
        {
            const parts value = raw_parts();
            if (value.upper != 0 || value.lower > static_cast<word_type>(std::numeric_limits<long long>::max()))
                throw std::overflow_error("uint256_t value does not fit in long long");
            return static_cast<long long>(value.lower);
        }

        [[nodiscard]] int get_int() const
        {
            const long long value = get_long_long();
            if (value > std::numeric_limits<int>::max())
                throw std::overflow_error("uint256_t value does not fit in int");
            return static_cast<int>(value);
        }

        [[nodiscard]] long get_long() const
        {
            const long long value = get_long_long();
            if (value > std::numeric_limits<long>::max())
                throw std::overflow_error("uint256_t value does not fit in long");
            return static_cast<long>(value);
        }

        constexpr uint256_t &operator+=(const uint256_t &rhs)
        {
            bool overflow = false;
            const parts result = add_parts(raw_parts(), rhs.raw_parts(), overflow);
            if (overflow)
                throw std::overflow_error("uint256_t addition overflow");
            upper = result.upper;
            lower = result.lower;
            return *this;
        }

        constexpr uint256_t &operator-=(const uint256_t &rhs)
        {
            if (compare(raw_parts(), rhs.raw_parts()) < 0)
                throw std::underflow_error("uint256_t subtraction underflow");
            const parts result = subtract_parts(raw_parts(), rhs.raw_parts());
            upper = result.upper;
            lower = result.lower;
            return *this;
        }

        uint256_t &operator*=(const uint256_t &rhs)
        {
            parts multiplicand = raw_parts();
            parts multiplier = rhs.raw_parts();
            parts result{0, 0};

            while (!is_zero(multiplier))
            {
                if ((multiplier.lower & 1) != 0)
                {
                    bool overflow = false;
                    result = add_parts(result, multiplicand, overflow);
                    if (overflow)
                        throw std::overflow_error("uint256_t multiplication overflow");
                }
                multiplier = shift_right_parts(multiplier);
                if (!is_zero(multiplier) && shift_left_parts(multiplicand))
                    throw std::overflow_error("uint256_t multiplication overflow");
            }

            upper = result.upper;
            lower = result.lower;
            return *this;
        }

        uint256_t &operator/=(const uint256_t &rhs)
        {
            if (rhs.is_zero())
                throw std::domain_error("uint256_t division by zero");
            parts remainder{};
            const parts quotient = divide_parts(raw_parts(), rhs.raw_parts(), remainder);
            upper = quotient.upper;
            lower = quotient.lower;
            return *this;
        }

        uint256_t &operator%=(const uint256_t &rhs)
        {
            if (rhs.is_zero())
                throw std::domain_error("uint256_t remainder by zero");
            parts remainder{};
            (void)divide_parts(raw_parts(), rhs.raw_parts(), remainder);
            upper = remainder.upper;
            lower = remainder.lower;
            return *this;
        }

        constexpr uint256_t &operator&=(const uint256_t &rhs) noexcept
        {
            upper &= rhs.upper;
            lower &= rhs.lower;
            return *this;
        }

        constexpr uint256_t &operator|=(const uint256_t &rhs) noexcept
        {
            upper |= rhs.upper;
            lower |= rhs.lower;
            return *this;
        }

        constexpr uint256_t &operator^=(const uint256_t &rhs) noexcept
        {
            upper ^= rhs.upper;
            lower ^= rhs.lower;
            return *this;
        }

        constexpr uint256_t &operator<<=(unsigned int count)
        {
            const parts value = raw_parts();
            if (count >= 256)
            {
                if (!is_zero(value))
                    throw std::overflow_error("uint256_t left shift overflow");
                return *this;
            }

            if (compare(value, shift_right_parts(parts{word_max, word_max}, count)) > 0)
                throw std::overflow_error("uint256_t left shift overflow");
            parts shifted = value;
            while (count-- != 0)
                (void)shift_left_parts(shifted);
            upper = shifted.upper;
            lower = shifted.lower;
            return *this;
        }

        constexpr uint256_t &operator>>=(unsigned int count) noexcept
        {
            if (count >= 256)
            {
                upper = 0;
                lower = 0;
                return *this;
            }
            const parts shifted = shift_right_parts(raw_parts(), count);
            upper = shifted.upper;
            lower = shifted.lower;
            return *this;
        }

        constexpr uint256_t &operator++() { return *this += 1; }
        constexpr uint256_t operator++(int)
        {
            uint256_t previous = *this;
            ++*this;
            return previous;
        }

        constexpr uint256_t &operator--() { return *this -= 1; }
        constexpr uint256_t operator--(int)
        {
            uint256_t previous = *this;
            --*this;
            return previous;
        }

        [[nodiscard]] constexpr uint256_t operator+() const noexcept { return *this; }
        [[nodiscard]] constexpr uint256_t operator~() const noexcept
        {
            return uint256_t(parts{~upper, ~lower});
        }

        friend constexpr uint256_t operator+(uint256_t lhs, const uint256_t &rhs) { return lhs += rhs; }
        friend constexpr uint256_t operator-(uint256_t lhs, const uint256_t &rhs) { return lhs -= rhs; }
        friend uint256_t operator*(uint256_t lhs, const uint256_t &rhs) { return lhs *= rhs; }
        friend uint256_t operator/(uint256_t lhs, const uint256_t &rhs) { return lhs /= rhs; }
        friend uint256_t operator%(uint256_t lhs, const uint256_t &rhs) { return lhs %= rhs; }
        friend constexpr uint256_t operator&(uint256_t lhs, const uint256_t &rhs) noexcept { return lhs &= rhs; }
        friend constexpr uint256_t operator|(uint256_t lhs, const uint256_t &rhs) noexcept { return lhs |= rhs; }
        friend constexpr uint256_t operator^(uint256_t lhs, const uint256_t &rhs) noexcept { return lhs ^= rhs; }
        friend constexpr uint256_t operator<<(uint256_t lhs, unsigned int count) { return lhs <<= count; }
        friend constexpr uint256_t operator>>(uint256_t lhs, unsigned int count) noexcept { return lhs >>= count; }

        friend constexpr bool operator==(const uint256_t &lhs, const uint256_t &rhs) noexcept
        {
            return lhs.upper == rhs.upper && lhs.lower == rhs.lower;
        }

        friend constexpr std::strong_ordering operator<=>(const uint256_t &lhs, const uint256_t &rhs) noexcept
        {
            const int order = compare(lhs.raw_parts(), rhs.raw_parts());
            if (order == 0)
                return std::strong_ordering::equal;
            return order < 0 ? std::strong_ordering::less : std::strong_ordering::greater;
        }

        friend std::ostream &operator<<(std::ostream &stream, const uint256_t &value)
        {
            return stream << value.to_string();
        }
    };
}

using uint256_t = etl::uint256_t;

#endif // ETL___INT___UINT256_HPP
