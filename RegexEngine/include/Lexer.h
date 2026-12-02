#pragma once

#include "Token.h"

#include <string>
#include <vector>

class Lexer
{
    public:
        explicit Lexer(std::string pattern);

        std::vector<Token> tokenize();

    private:
        std::string pattern_;
        size_t index_ = 0;

        bool isAtEnd() const;
        char currentChar() const;
        char consumeChar();
        Token makeLiteral(char value, int position) const;
        Token readEscape(int position);
};
