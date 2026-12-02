#pragma once

#include "AST.h"

#include <string>
#include <vector>

class RegexMatcher
{
    public:
        bool matches(const ASTNode& root, const std::string& text) const;

    private:
        std::vector<size_t> endsAfter(const ASTNode& node, const std::string& text, size_t pos) const;
        std::vector<size_t> endsAfterConcatenation(const ConcatenationNode& node, const std::string& text, size_t pos) const;
        std::vector<size_t> endsAfterAlternation(const AlternationNode& node, const std::string& text, size_t pos) const;
        std::vector<size_t> endsAfterRepetition(const RepetitionNode& node, const std::string& text, size_t pos) const;

        static bool charMatchesClass(char value, const CharacterClassNode& node);
        static void addUnique(std::vector<size_t>& positions, size_t value);
};
