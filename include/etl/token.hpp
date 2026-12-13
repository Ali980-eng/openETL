#include <iostream>
 
#include "hash.hpp"
 
#pragma once
#ifndef ETL___TOKEN_HPP
#define ETL___TOKEN_HPP

namespace etl {        
    using token = std::pair<std::string, uint8_t>;

    class key_map {
        private:
        std::string keyWord;
        std::unordered_map<std::string, std::string> elements;
        
        public:
        key_map() = default;
        
        ~key_map() = default;
        
        key_map(const std::string& element) noexcept : 
        keyWord(element) {}

        key_map(const key_map& other) noexcept : 
        keyWord(other.keyWord), 
        elements(other.elements) {}

        void set(const std::string& element) noexcept { keyWord = element; }

        const std::string& get() noexcept { return keyWord; }

        size_t size() noexcept { return elements.size(); }

        std::string operator[](const std::string& key) { return elements.at(key); }

        void operator<<(const std::string& element) noexcept { elements[element] = keyWord; }

        void operator=(const key_map& other) {
            keyWord = other.keyWord;
            elements = other.elements;
        }
    };

    class tokenizer {
        private:
        hash_enum id_number;
         std::vector<token> result;

        public:
        tokenizer() noexcept = default;
        ~tokenizer() noexcept = default;

        tokenizer(const hash_enum& idNum) noexcept : id_number(idNum) {}

        inline const  std::vector<token>& get() noexcept { return result; }

        inline void operator<<(const std::string& token_name) noexcept {
            result.push_back(token(token_name, id_number[token_name]));
        }

        inline void operator<<(const  std::vector<std::string>& tokens) noexcept {
            for(std::string token_name : tokens) {
                result.push_back(token(token_name, id_number[token_name]));
            }
        }

        inline token operator[](const size_t index) noexcept { return result[index]; }
    };
}

#endif // ETL___TOKEN_HPP