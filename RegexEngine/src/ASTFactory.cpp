#include "ASTFactory.h"

std::unique_ptr<ASTNode> ASTFactory::createLiteral(char value) const
{
    return std::make_unique<LiteralNode>(value);
}

std::unique_ptr<ASTNode> ASTFactory::createWildcard() const
{
    return std::make_unique<WildcardNode>();
}

std::unique_ptr<ASTNode> ASTFactory::createConcatenation(std::vector<std::unique_ptr<ASTNode>> parts) const
{
    return std::make_unique<ConcatenationNode>(std::move(parts));
}

std::unique_ptr<ASTNode> ASTFactory::createAlternation(std::vector<std::unique_ptr<ASTNode>> alternatives) const
{
    return std::make_unique<AlternationNode>(std::move(alternatives));
}

std::unique_ptr<ASTNode> ASTFactory::createRepetition(std::unique_ptr<ASTNode> child, RepetitionType type) const
{
    return std::make_unique<RepetitionNode>(std::move(child), type);
}

std::unique_ptr<ASTNode> ASTFactory::createGroup(std::unique_ptr<ASTNode> child) const
{
    return std::make_unique<GroupNode>(std::move(child));
}

std::unique_ptr<ASTNode> ASTFactory::createCharacterClass(bool negated, std::vector<CharacterClassItem> items) const
{
    return std::make_unique<CharacterClassNode>(negated, std::move(items));
}
