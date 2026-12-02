#pragma once

#include "AST.h"

#include <memory>
#include <vector>

// Factory Pattern (Simple Factory)

class ASTFactory
{
    public:
        std::unique_ptr<ASTNode> createLiteral(char value) const;
        std::unique_ptr<ASTNode> createWildcard() const;
        std::unique_ptr<ASTNode> createConcatenation(std::vector<std::unique_ptr<ASTNode>> parts) const;
        std::unique_ptr<ASTNode> createAlternation(std::vector<std::unique_ptr<ASTNode>> alternatives) const;
        std::unique_ptr<ASTNode> createRepetition(std::unique_ptr<ASTNode> child, RepetitionType type) const;
        std::unique_ptr<ASTNode> createGroup(std::unique_ptr<ASTNode> child) const;
        std::unique_ptr<ASTNode> createCharacterClass(bool negated, std::vector<CharacterClassItem> items) const;
};
