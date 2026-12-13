/**
 * @file statistics.hpp
 * @brief Named weighted values and a container for accumulating statistics.
 */

#pragma once
#ifndef ETL___STATISTICS_HPP
#define ETL___STATISTICS_HPP

#include <cstddef>
#include <limits>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <utility>

namespace etl
{
    /**
     * @brief A named statistical value.
     * @tparam T Arithmetic type used to represent the value.
     */
    template <typename T = double>
    class KeyValuePair
    {
        static_assert(std::is_arithmetic_v<T> && !std::is_same_v<T, bool>,
            "KeyValuePair requires a non-boolean arithmetic value type");

    private:
        std::string key_;
        T value_;

    public:
        /**
         * @brief Creates a named value.
         * @param key Identifier for this value.
         * @param value Initial value.
         */
        explicit KeyValuePair(std::string key, T value = T{1})
            : key_(std::move(key)), value_(value)
        {
        }

        /**
         * @brief Gets the identifier.
         * @return Constant reference to the identifier.
         */
        const std::string& get_key() const noexcept
        {
            return key_;
        }

        /**
         * @brief Gets the stored value.
         * @return The stored value.
         */
        T get_value() const noexcept
        {
            return value_;
        }

        /**
         * @brief Replaces the stored value.
         * @param value New value.
         */
        void setWeight(T value) noexcept
        {
            value_ = value;
        }
    };

    /**
     * @brief Stores and accumulates numeric values by string identifier.
     *
     * @details Inserting a new key stores its supplied weight. Inserting an
     * existing key adds the supplied weight to its current value. The default
     * weight is one, so repeated default insertions count occurrences.
     *
     * @tparam T Arithmetic type used for weights; defaults to @c double.
     *
     * @par Example
     * @code
     * etl::StatisticsContainer<> counts;
     * counts.insert("apples");
     * counts.insert("apples", 2.5);
     * double apples = counts.get_value("apples"); // 3.5
     * @endcode
     */
    template <typename T = double>
    class StatisticsContainer
    {
        static_assert(std::is_arithmetic_v<T> && !std::is_same_v<T, bool>,
            "StatisticsContainer requires a non-boolean arithmetic value type");

    private:
        std::unordered_map<std::string, T> values_;

        /**
         * @brief Adds two values, reporting integral overflow.
         */
        static T checked_add(T left, T right)
        {
            if constexpr (std::is_integral_v<T>)
            {
                if constexpr (std::is_signed_v<T>)
                {
                    if ((right > 0 && left > std::numeric_limits<T>::max() - right) ||
                        (right < 0 && left < std::numeric_limits<T>::lowest() - right))
                    {
                        throw std::overflow_error("Statistics value overflow");
                    }
                }
                else if (left > std::numeric_limits<T>::max() - right)
                {
                    throw std::overflow_error("Statistics value overflow");
                }
            }

            return static_cast<T>(left + right);
        }

    public:
        /**
         * @brief Inserts a weight or adds it to an existing key.
         * @param key Identifier to insert or update.
         * @param weight Weight to store or accumulate; defaults to one.
         * @throws std::overflow_error if adding integral weights overflows @c T.
         */
        void insert(const std::string& key, T weight = T{1})
        {
            auto position = values_.find(key);
            if (position == values_.end())
            {
                values_.emplace(key, weight);
                return;
            }

            const T updated_value = checked_add(position->second, weight);
            position->second = updated_value;
        }

        /**
         * @brief Sets the value for a key, replacing any previous value.
         * @param key Identifier to insert or update.
         * @param value Value to store.
         */
        void set_weight(const std::string& key, T value)
        {
            values_.insert_or_assign(key, value);
        }

        /**
         * @brief Gets the value associated with a key.
         * @param key Identifier to look up.
         * @return The stored value.
         * @throws std::out_of_range if @p key is not present.
         */
        T get_value(const std::string& key) const
        {
            return values_.at(key);
        }

        /**
         * @brief Checks whether a key is present.
         * @param key Identifier to look up.
         * @return @c true if the key exists; otherwise @c false.
         */
        bool find(const std::string& key) const
        {
            return values_.find(key) != values_.end();
        }

        /**
         * @brief Removes an entry.
         * @param key Identifier to remove.
         * @return @c true if an entry was removed; otherwise @c false.
         */
        bool erase(const std::string& key)
        {
            return values_.erase(key) != 0;
        }

        /**
         * @brief Removes every entry.
         */
        void clear() noexcept
        {
            values_.clear();
        }

        /**
         * @brief Gets the number of distinct keys.
         * @return Number of stored entries.
         */
        std::size_t size() const noexcept
        {
            return values_.size();
        }

        /**
         * @brief Checks whether the container has no entries.
         * @return @c true when empty; otherwise @c false.
         */
        bool empty() const noexcept
        {
            return values_.empty();
        }

        /**
         * @brief Sums the weights of all entries.
         * @return Sum of all stored values, or zero when empty.
         * @throws std::overflow_error if summing integral values overflows @c T.
         */
        T total_weight() const
        {
            T total{};
            for (const auto& entry : values_)
            {
                total = checked_add(total, entry.second);
            }
            return total;
        }
    };
}

#endif // ETL___STATISTICS_HPP