#pragma once

#include <string>

enum class TokenType
{
    Literal,
    Alternation,
    Star,
    Plus,
    Question,
    LeftParen,
    RightParen,
    LeftBracket,
    RightBracket,
    Dash,
    Caret,
    Dot,
    Escape,
    End
};

struct Token
{
    TokenType type = TokenType::End;
    char value = '\0';
    int position = 0;
};

std::string tokenTypeToString(TokenType type);
std::string tokenToString(const Token& token);

char tokenAsCharacter(const Token& token);
bool tokenHasCharacter(TokenType type);
