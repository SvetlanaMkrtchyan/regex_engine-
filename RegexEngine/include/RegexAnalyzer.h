#pragma once

#include "AST.h"

#include <string>

struct AnalysisResult
{
    std::string pattern;
    bool containsAlternation = false;
    bool containsGrouping = false;
    bool containsRepetition = false;
    bool containsCharacterClass = false;
    bool containsWildcard = false;
    int literalCount = 0;
    int maximumNestingDepth = 0;
};

class RegexAnalyzer
{
    public:
        AnalysisResult analyze(const ASTNode& root, const std::string& pattern) const;
        std::string format(const AnalysisResult& result, const ASTNode& root) const;

    private:
        void visit(const ASTNode& node, AnalysisResult& result, int groupDepth) const;
        static std::string yesNo(bool value);
};
