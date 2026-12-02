#include "Token.h"

#include <stdexcept>

std::string tokenTypeToString(TokenType type)
{
    switch (type)
    {
    case TokenType::Literal:
        return "Literal";
    case TokenType::Alternation:
        return "Alternation";
    case TokenType::Star:
        return "Star";
    case TokenType::Plus:
        return "Plus";
    case TokenType::Question:
        return "Question";
    case TokenType::LeftParen:
        return "LeftParen";
    case TokenType::RightParen:
        return "RightParen";
    case TokenType::LeftBracket:
        return "LeftBracket";
    case TokenType::RightBracket:
        return "RightBracket";
    case TokenType::Dash:
        return "Dash";
    case TokenType::Caret:
        return "Caret";
    case TokenType::Dot:
        return "Dot";
    case TokenType::Escape:
        return "Escape";
    case TokenType::End:
        return "End";
    }

    return "Unknown";
}

std::string tokenToString(const Token& token)
{
    if (token.type == TokenType::Literal)
    {
        std::string text = "Literal(";
        text += token.value;
        text += ")";
        return text;
    }

    return tokenTypeToString(token.type);
}

bool tokenHasCharacter(TokenType type)
{
    return type != TokenType::End && type != TokenType::Escape;
}

char tokenAsCharacter(const Token& token)
{
    switch (token.type)
    {
    case TokenType::Literal:
        return token.value;
    case TokenType::Alternation:
        return '|';
    case TokenType::Star:
        return '*';
    case TokenType::Plus:
        return '+';
    case TokenType::Question:
        return '?';
    case TokenType::LeftParen:
        return '(';
    case TokenType::RightParen:
        return ')';
    case TokenType::LeftBracket:
        return '[';
    case TokenType::RightBracket:
        return ']';
    case TokenType::Dash:
        return '-';
    case TokenType::Caret:
        return '^';
    case TokenType::Dot:
        return '.';
    default:
        throw std::logic_error("This token does not represent a character.");
    }
}
