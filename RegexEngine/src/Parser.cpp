#include "Parser.h"
#include "RegexException.h"

Parser::Parser(std::vector<Token> tokens)
    : tokens_(std::move(tokens))
{
}

const Token& Parser::current() const
{
    return tokens_[index_];
}

bool Parser::check(TokenType type) const
{
    return current().type == type;
}

bool Parser::isAtEnd() const
{
    return check(TokenType::End);
}

void Parser::advance()
{
    if (!isAtEnd())
    {
        index_++;
    }
}

bool Parser::canStartAtom() const
{
    const TokenType type = current().type;
    return type == TokenType::Literal
        || type == TokenType::LeftParen
        || type == TokenType::LeftBracket
        || type == TokenType::Dot
        || type == TokenType::Dash
        || type == TokenType::Caret;
}

std::unique_ptr<ASTNode> Parser::parse()
{
    if (isAtEnd())
    {
        throw RegexException("Regex cannot be empty.");
    }

    std::unique_ptr<ASTNode> tree = parseAlternation();

    if (check(TokenType::RightParen))
    {
        throw RegexException("Unexpected ')'.");
    }

    if (check(TokenType::RightBracket))
    {
        throw RegexException("Unexpected ']'.");
    }

    if (!isAtEnd())
    {
        throw RegexException("Unexpected character in regex.");
    }

    return tree;
}

std::unique_ptr<ASTNode> Parser::parseAlternation()
{
    std::vector<std::unique_ptr<ASTNode>> alternatives;
    alternatives.push_back(parseConcatenation());

    while (check(TokenType::Alternation))
    {
        advance();

        if (isAtEnd() || check(TokenType::RightParen) || check(TokenType::Alternation))
        {
            throw RegexException("Alternation operator '|' must have an expression after it.");
        }

        alternatives.push_back(parseConcatenation());
    }

    if (alternatives.size() == 1)
    {
        return std::move(alternatives[0]);
    }

    return factory_.createAlternation(std::move(alternatives));
}

std::unique_ptr<ASTNode> Parser::parseConcatenation()
{
    std::vector<std::unique_ptr<ASTNode>> parts;

    if (!canStartAtom())
    {
        if (check(TokenType::Alternation))
        {
            throw RegexException("Alternation operator '|' must have an expression before it.");
        }
        if (check(TokenType::Star) || check(TokenType::Plus) || check(TokenType::Question))
        {
            throw RegexException("Repetition operator must follow an expression.");
        }
        if (check(TokenType::RightParen))
        {
            throw RegexException("Unexpected ')'.");
        }
        if (check(TokenType::RightBracket))
        {
            throw RegexException("Unexpected ']'.");
        }

        throw RegexException("Expected a regex atom.");
    }

    while (canStartAtom())
    {
        parts.push_back(parseRepetition());
    }

    if (parts.size() == 1)
    {
        return std::move(parts[0]);
    }

    return factory_.createConcatenation(std::move(parts));
}

std::unique_ptr<ASTNode> Parser::parseRepetition()
{
    std::unique_ptr<ASTNode> node = parseAtom();

    if (check(TokenType::Star) || check(TokenType::Plus) || check(TokenType::Question))
    {
        RepetitionType type = RepetitionType::Star;
        if (check(TokenType::Plus))
        {
            type = RepetitionType::Plus;
        }
        else if (check(TokenType::Question))
        {
            type = RepetitionType::Optional;
        }

        advance();

        if (check(TokenType::Star) || check(TokenType::Plus) || check(TokenType::Question))
        {
            throw RegexException("Multiple repetition operators are not allowed.");
        }

        node = factory_.createRepetition(std::move(node), type);
    }

    return node;
}

std::unique_ptr<ASTNode> Parser::parseAtom()
{
    if (check(TokenType::Literal))
    {
        const char value = current().value;
        advance();
        return factory_.createLiteral(value);
    }

    if (check(TokenType::Dash) || check(TokenType::Caret))
    {
        const char value = tokenAsCharacter(current());
        advance();
        return factory_.createLiteral(value);
    }

    if (check(TokenType::Dot))
    {
        advance();
        return factory_.createWildcard();
    }

    if (check(TokenType::LeftParen))
    {
        return parseGroup();
    }

    if (check(TokenType::LeftBracket))
    {
        return parseCharacterClass();
    }

    if (check(TokenType::RightParen))
    {
        throw RegexException("Unexpected ')'.");
    }

    if (check(TokenType::Star) || check(TokenType::Plus) || check(TokenType::Question))
    {
        throw RegexException("Repetition operator must follow an expression.");
    }

    throw RegexException("Expected a literal, group, character class, or wildcard.");
}

std::unique_ptr<ASTNode> Parser::parseGroup()
{
    advance(); // consume '('

    if (check(TokenType::RightParen))
    {
        throw RegexException("Empty group '()' is not allowed.");
    }

    if (isAtEnd())
    {
        throw RegexException("Missing closing ')'.");
    }

    std::unique_ptr<ASTNode> inner = parseAlternation();

    if (!check(TokenType::RightParen))
    {
        throw RegexException("Missing closing ')'.");
    }

    advance();
    return factory_.createGroup(std::move(inner));
}

char Parser::consumeClassCharacter()
{
    if (check(TokenType::RightBracket) || isAtEnd())
    {
        throw RegexException("Incomplete character range.");
    }

    if (!tokenHasCharacter(current().type))
    {
        throw RegexException("Invalid character inside character class.");
    }

    const char value = tokenAsCharacter(current());
    advance();
    return value;
}

std::unique_ptr<ASTNode> Parser::parseCharacterClass()
{
    advance(); // consume '['

    if (isAtEnd())
    {
        throw RegexException("Missing closing ']'.");
    }

    bool negated = false;
    if (check(TokenType::Caret))
    {
        negated = true;
        advance();
    }

    std::vector<CharacterClassItem> items;

    while (!check(TokenType::RightBracket) && !isAtEnd())
    {
        const char start = consumeClassCharacter();

        if (check(TokenType::Dash))
        {
            advance(); // consume '-'

            if (check(TokenType::RightBracket) || isAtEnd())
            {
                throw RegexException("Incomplete character range. Expected a character after '-'.");
            }

            const char end = consumeClassCharacter();
            if (static_cast<unsigned char>(start) > static_cast<unsigned char>(end))
            {
                throw RegexException("Character range is reversed. The first character must come before the last.");
            }

            CharacterClassItem item;
            item.isRange = true;
            item.start = start;
            item.end = end;
            items.push_back(item);
        }
        else
        {
            CharacterClassItem item;
            item.isRange = false;
            item.start = start;
            item.end = start;
            items.push_back(item);
        }
    }

    if (!check(TokenType::RightBracket))
    {
        throw RegexException("Missing closing ']'.");
    }

    if (items.empty())
    {
        throw RegexException("Character class cannot be empty.");
    }

    advance();
    return factory_.createCharacterClass(negated, std::move(items));
}
