#include "RegexMatcher.h"

bool RegexMatcher::matches(const ASTNode& root, const std::string& text) const
{
    const std::vector<size_t> ends = endsAfter(root, text, 0);
    for (size_t end : ends)
    {
        if (end == text.size())
        {
            return true;
        }
    }
    return false;
}

void RegexMatcher::addUnique(std::vector<size_t>& positions, size_t value)
{
    for (size_t existing : positions)
    {
        if (existing == value)
        {
            return;
        }
    }
    positions.push_back(value);
}

bool RegexMatcher::charMatchesClass(char value, const CharacterClassNode& node)
{
    bool found = false;
    for (const CharacterClassItem& item : node.items())
    {
        if (item.isRange)
        {
            if (value >= item.start && value <= item.end)
            {
                found = true;
            }
        }
        else if (value == item.start)
        {
            found = true;
        }
    }

    if (node.negated())
    {
        return !found;
    }
    return found;
}

std::vector<size_t> RegexMatcher::endsAfter(const ASTNode& node, const std::string& text, size_t pos) const
{
    if (const auto* literal = dynamic_cast<const LiteralNode*>(&node))
    {
        if (pos < text.size() && text[pos] == literal->value())
        {
            return { pos + 1 };
        }
        return {};
    }

    if (dynamic_cast<const WildcardNode*>(&node) != nullptr)
    {
        if (pos < text.size())
        {
            return { pos + 1 };
        }
        return {};
    }

    if (const auto* group = dynamic_cast<const GroupNode*>(&node))
    {
        return endsAfter(group->child(), text, pos);
    }

    if (const auto* klass = dynamic_cast<const CharacterClassNode*>(&node))
    {
        if (pos < text.size() && charMatchesClass(text[pos], *klass))
        {
            return { pos + 1 };
        }
        return {};
    }

    if (const auto* concat = dynamic_cast<const ConcatenationNode*>(&node))
    {
        return endsAfterConcatenation(*concat, text, pos);
    }

    if (const auto* alt = dynamic_cast<const AlternationNode*>(&node))
    {
        return endsAfterAlternation(*alt, text, pos);
    }

    if (const auto* repetition = dynamic_cast<const RepetitionNode*>(&node))
    {
        return endsAfterRepetition(*repetition, text, pos);
    }

    return {};
}

std::vector<size_t> RegexMatcher::endsAfterConcatenation(const ConcatenationNode& node, const std::string& text, size_t pos) const
{
    std::vector<size_t> positions = { pos };
    const std::vector<const ASTNode*> parts = node.children();

    for (const ASTNode* part : parts)
    {
        std::vector<size_t> nextPositions;
        for (size_t current : positions)
        {
            const std::vector<size_t> ends = endsAfter(*part, text, current);
            for (size_t end : ends)
            {
                addUnique(nextPositions, end);
            }
        }
        positions = nextPositions;
        if (positions.empty())
        {
            break;
        }
    }

    return positions;
}

std::vector<size_t> RegexMatcher::endsAfterAlternation(const AlternationNode& node, const std::string& text, size_t pos) const
{
    std::vector<size_t> positions;
    const std::vector<const ASTNode*> alternatives = node.children();

    for (const ASTNode* alternative : alternatives)
    {
        const std::vector<size_t> ends = endsAfter(*alternative, text, pos);
        for (size_t end : ends)
        {
            addUnique(positions, end);
        }
    }

    return positions;
}

std::vector<size_t> RegexMatcher::endsAfterRepetition(const RepetitionNode& node, const std::string& text, size_t pos) const
{
    std::vector<size_t> positions;
    if (node.type() == RepetitionType::Star || node.type() == RepetitionType::Optional)
    {
        positions.push_back(pos);
    }

    std::vector<size_t> frontier = { pos };
    const int maxRepeats = (node.type() == RepetitionType::Optional) ? 1 : 10000;

    for (int repeat = 0; repeat < maxRepeats; ++repeat)
    {
        std::vector<size_t> nextFrontier;
        for (size_t current : frontier)
        {
            const std::vector<size_t> ends = endsAfter(node.child(), text, current);
            for (size_t end : ends)
            {
                // The child must consume at least one character, otherwise * would loop forever.
                if (end > current)
                {
                    addUnique(positions, end);
                    addUnique(nextFrontier, end);
                }
            }
        }

        if (nextFrontier.empty())
        {
            break;
        }
        frontier = nextFrontier;
    }

    return positions;
}
