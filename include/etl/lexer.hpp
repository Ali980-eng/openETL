#include "token.hpp"
 

#pragma once
#ifndef ETL___LEXER_HPP
#define ETL___LEXER_HPP

namespace etl {
    class lexer {
        private:
        tokenizer line_tok;
         std::vector<std::string> split_line;

        public:
        lexer() noexcept = default;
        ~lexer() noexcept = default;

        lexer(tokenizer tok) noexcept : line_tok(tok) {}
    };
}

#endif // ETL___LEXER_HPP