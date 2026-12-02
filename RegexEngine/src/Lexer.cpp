#include "Lexer.h"
#include "RegexException.h"

Lexer::Lexer(std::string pattern)
    : pattern_(std::move(pattern))
{
}

bool Lexer::isAtEnd() const
{
    return index_ >= pattern_.size();
}

char Lexer::currentChar() const
{
    return pattern_[index_];
}

char Lexer::consumeChar()
{
    char value = pattern_[index_];
    index_++;
    return value;
}

Token Lexer::makeLiteral(char value, int position) const
{
    Token token;
    token.type = TokenType::Literal;
    token.value = value;
    token.position = position;
    return token;
}

Token Lexer::readEscape(int position)
{
    if (isAtEnd())
    {
        throw RegexException("Escape character '\\' must be followed by a character.");
    }

    const char escaped = consumeChar();

    bool isAllowed = false;
    if (escaped == '*') isAllowed = true;
    if (escaped == '+') isAllowed = true;
    if (escaped == '?') isAllowed = true;
    if (escaped == '|') isAllowed = true;
    if (escaped == '(') isAllowed = true;
    if (escaped == ')') isAllowed = true;
    if (escaped == '[') isAllowed = true;
    if (escaped == ']') isAllowed = true;
    if (escaped == '.') isAllowed = true;
    if (escaped == '\\') isAllowed = true;

    if (!isAllowed)
    {
        std::string message = "Unknown escape sequence '\\";
        message += escaped;
        message += "'.";
        throw RegexException(message);
    }

    return makeLiteral(escaped, position);
}

std::vector<Token> Lexer::tokenize()
{
    std::vector<Token> tokens;
    index_ = 0;

    while (!isAtEnd())
    {
        const int position = static_cast<int>(index_);
        const char current = consumeChar();

        Token token;
        token.position = position;
        token.value = current;

        if (current == '\\')
        {
            tokens.push_back(readEscape(position));
            continue;
        }

        switch (current)
        {
        case '|':
            token.type = TokenType::Alternation;
            break;
        case '*':
            token.type = TokenType::Star;
            break;
        case '+':
            token.type = TokenType::Plus;
            break;
        case '?':
            token.type = TokenType::Question;
            break;
        case '(':
            token.type = TokenType::LeftParen;
            break;
        case ')':
            token.type = TokenType::RightParen;
            break;
        case '[':
            token.type = TokenType::LeftBracket;
            break;
        case ']':
            token.type = TokenType::RightBracket;
            break;
        case '-':
            token.type = TokenType::Dash;
            break;
        case '^':
            token.type = TokenType::Caret;
            break;
        case '.':
            token.type = TokenType::Dot;
            break;
        default:
            token.type = TokenType::Literal;
            break;
        }

        tokens.push_back(token);
    }

    Token endToken;
    endToken.type = TokenType::End;
    endToken.position = static_cast<int>(pattern_.size());
    tokens.push_back(endToken);

    return tokens;
}
