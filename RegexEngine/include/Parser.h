#pragma once

#include "AST.h"
#include "ASTFactory.h"
#include "Token.h"

#include <memory>
#include <vector>

class Parser
{
    public:
        explicit Parser(std::vector<Token> tokens);

        std::unique_ptr<ASTNode> parse();

    private:
        std::vector<Token> tokens_;
        size_t index_ = 0;
        ASTFactory factory_;

        const Token& current() const;
        bool check(TokenType type) const;
        bool isAtEnd() const;
        void advance();

        std::unique_ptr<ASTNode> parseAlternation();
        std::unique_ptr<ASTNode> parseConcatenation();
        std::unique_ptr<ASTNode> parseRepetition();
        std::unique_ptr<ASTNode> parseAtom();
        std::unique_ptr<ASTNode> parseGroup();
        std::unique_ptr<ASTNode> parseCharacterClass();

        bool canStartAtom() const;
        char consumeClassCharacter();
};
