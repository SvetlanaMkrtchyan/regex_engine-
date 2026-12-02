#include "AST.h"

char repetitionSymbol(RepetitionType type)
{
    switch (type)
    {
    case RepetitionType::Star:
        return '*';
    case RepetitionType::Plus:
        return '+';
    case RepetitionType::Optional:
        return '?';
    }

    return '?';
}

void ASTNode::print(std::ostream& out) const
{
    out << label() << "\n";

    const std::vector<const ASTNode*> childList = children();
    for (size_t i = 0; i < childList.size(); ++i)
    {
        const bool last = (i == childList.size() - 1);
        childList[i]->print(out, "", last);
    }
}

void ASTNode::print(std::ostream& out, const std::string& prefix, bool isLast) const
{
    out << prefix;
    out << (isLast ? "└── " : "├── ");
    out << label() << "\n";

    const std::vector<const ASTNode*> childList = children();
    const std::string childPrefix = prefix + (isLast ? "    " : "│   ");

    for (size_t i = 0; i < childList.size(); ++i)
    {
        const bool last = (i == childList.size() - 1);
        childList[i]->print(out, childPrefix, last);
    }
}

LiteralNode::LiteralNode(char value)
    : value_(value)
{
}

char LiteralNode::value() const
{
    return value_;
}

std::string LiteralNode::label() const
{
    std::string text = "Literal: ";
    text += value_;
    return text;
}

std::vector<const ASTNode*> LiteralNode::children() const
{
    return {};
}

std::string WildcardNode::label() const
{
    return "Wildcard: .";
}

std::vector<const ASTNode*> WildcardNode::children() const
{
    return {};
}

ConcatenationNode::ConcatenationNode(std::vector<std::unique_ptr<ASTNode>> parts)
    : parts_(std::move(parts))
{
}

std::string ConcatenationNode::label() const
{
    return "Concatenation";
}

std::vector<const ASTNode*> ConcatenationNode::children() const
{
    std::vector<const ASTNode*> result;
    for (const auto& part : parts_)
    {
        result.push_back(part.get());
    }
    return result;
}

AlternationNode::AlternationNode(std::vector<std::unique_ptr<ASTNode>> alternatives)
    : alternatives_(std::move(alternatives))
{
}

std::string AlternationNode::label() const
{
    return "Alternation";
}

std::vector<const ASTNode*> AlternationNode::children() const
{
    std::vector<const ASTNode*> result;
    for (const auto& alternative : alternatives_)
    {
        result.push_back(alternative.get());
    }
    return result;
}

RepetitionNode::RepetitionNode(std::unique_ptr<ASTNode> child, RepetitionType type)
    : child_(std::move(child))
    , type_(type)
{
}

RepetitionType RepetitionNode::type() const
{
    return type_;
}

const ASTNode& RepetitionNode::child() const
{
    return *child_;
}

std::string RepetitionNode::label() const
{
    std::string text = "Repetition: ";
    text += repetitionSymbol(type_);
    return text;
}

std::vector<const ASTNode*> RepetitionNode::children() const
{
    return { child_.get() };
}

GroupNode::GroupNode(std::unique_ptr<ASTNode> child)
    : child_(std::move(child))
{
}

const ASTNode& GroupNode::child() const
{
    return *child_;
}

std::string GroupNode::label() const
{
    return "Group";
}

std::vector<const ASTNode*> GroupNode::children() const
{
    return { child_.get() };
}

CharacterClassNode::CharacterClassNode(bool negated, std::vector<CharacterClassItem> items)
    : negated_(negated)
    , items_(std::move(items))
{
}

bool CharacterClassNode::negated() const
{
    return negated_;
}

const std::vector<CharacterClassItem>& CharacterClassNode::items() const
{
    return items_;
}

std::string CharacterClassNode::label() const
{
    std::string text = "CharacterClass: [";
    if (negated_)
    {
        text += "^";
    }

    for (const CharacterClassItem& item : items_)
    {
        text += item.start;
        if (item.isRange)
        {
            text += "-";
            text += item.end;
        }
    }

    text += "]";
    return text;
}

std::vector<const ASTNode*> CharacterClassNode::children() const
{
    return {};
}
