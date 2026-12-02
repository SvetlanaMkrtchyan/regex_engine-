#pragma once

#include "AST.h"
#include "RegexAnalyzer.h"
#include "Token.h"

#include <memory>
#include <string>
#include <vector>

class RegexEngine
{
    public:
        struct Result
        {
            bool valid = false;
            std::string errorMessage;
            std::vector<Token> tokens;
            std::unique_ptr<ASTNode> ast;
            AnalysisResult analysis;
            bool didMatch = false;
            bool matched = false;
        };

        Result analyze(const std::string& pattern) const;
        Result analyzeAndMatch(const std::string& pattern, const std::string& text) const;
};
