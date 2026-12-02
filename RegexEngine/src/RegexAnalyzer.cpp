#include "RegexAnalyzer.h"

#include <sstream>

std::string RegexAnalyzer::yesNo(bool value)
{
    return value ? "YES" : "NO";
}

void RegexAnalyzer::visit(const ASTNode& node, AnalysisResult& result, int groupDepth) const
{
    if (dynamic_cast<const LiteralNode*>(&node) != nullptr)
    {
        result.literalCount++;
    }
    else if (dynamic_cast<const WildcardNode*>(&node) != nullptr)
    {
        result.containsWildcard = true;
    }
    else if (dynamic_cast<const AlternationNode*>(&node) != nullptr)
    {
        result.containsAlternation = true;
    }
    else if (dynamic_cast<const RepetitionNode*>(&node) != nullptr)
    {
        result.containsRepetition = true;
    }
    else if (dynamic_cast<const CharacterClassNode*>(&node) != nullptr)
    {
        result.containsCharacterClass = true;
    }
    else if (dynamic_cast<const GroupNode*>(&node) != nullptr)
    {
        result.containsGrouping = true;
        groupDepth++;
        if (groupDepth > result.maximumNestingDepth)
        {
            result.maximumNestingDepth = groupDepth;
        }
    }

    const std::vector<const ASTNode*> childList = node.children();
    for (const ASTNode* child : childList)
    {
        visit(*child, result, groupDepth);
    }
}

AnalysisResult RegexAnalyzer::analyze(const ASTNode& root, const std::string& pattern) const
{
    AnalysisResult result;
    result.pattern = pattern;
    visit(root, result, 0);
    return result;
}

std::string RegexAnalyzer::format(const AnalysisResult& result, const ASTNode& root) const
{
    std::ostringstream out;
    out << "Regex: " << result.pattern << "\n\n";
    out << "Analysis:\n\n";
    out << "Contains alternation: " << yesNo(result.containsAlternation) << "\n";
    out << "Contains grouping: " << yesNo(result.containsGrouping) << "\n";
    out << "Contains repetition: " << yesNo(result.containsRepetition) << "\n";
    out << "Contains character class: " << yesNo(result.containsCharacterClass) << "\n";
    out << "Contains wildcard: " << yesNo(result.containsWildcard) << "\n\n";
    out << "Number of literals: " << result.literalCount << "\n\n";
    out << "Maximum nesting depth: " << result.maximumNestingDepth << "\n\n";
    out << "AST:\n";
    root.print(out);
    return out.str();
}
