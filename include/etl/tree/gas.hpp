// gas: generalized abstract syntax tree
#include "binary.hpp"
#include "etl/token.hpp"
#include "etl/hash.hpp"

#pragma once
#ifndef ETL___TREE___GAS_HPP
#define ETL___TREE___GAS_HPP

namespace etl
{
    namespace tree
    {
        class gas
        {
        private:
            binary<std::string, false> tree;
            etl::hash_enum hash_order;

        public:
            gas() = default;
            ~gas() = default;

            gas(const std::initializer_list<std::string> &list) noexcept : hash_order(list)
            {
                for (std::string element : list)
                {
                    tree.add(true, element);
                }
            }

            gas(const gas &other) noexcept : tree(other.tree), hash_order(other.hash_order) {}

            inline auto begin() noexcept
            {
                return tree.begin();
            }

            inline auto end() noexcept
            {
                return tree.end();
            }

            constexpr inline size_t size() noexcept
            {
                return tree.size();
            }

            inline void operator=(const gas &other) noexcept
            {
                tree = other.tree;
                hash_order = other.hash_order;
            }
        }
    }
}

#endif // ETL___TREE___GAS_HPP