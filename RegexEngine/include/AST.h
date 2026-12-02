#pragma once

#include <memory>
#include <ostream>
#include <string>
#include <vector>

// Composite Pattern

enum class RepetitionType
{
    Star,     // *
    Plus,     // +
    Optional  // ?
};

struct CharacterClassItem
{
    bool isRange = false;
    char start = '\0';
    char end = '\0';
};

class ASTNode
{
    public:
        virtual ~ASTNode() = default;

        virtual std::string label() const = 0;
        virtual std::vector<const ASTNode*> children() const = 0;

        // Prints this node and all children using a tree layout.
        void print(std::ostream& out) const;
        void print(std::ostream& out, const std::string& prefix, bool isLast) const;
};

class LiteralNode : public ASTNode
{
    public:
        explicit LiteralNode(char value);

        char value() const;
        std::string label() const override;
        std::vector<const ASTNode*> children() const override;

    private:
        char value_;
};

class WildcardNode : public ASTNode
{
    public:
        WildcardNode() = default;

        std::string label() const override;
        std::vector<const ASTNode*> children() const override;
};

class ConcatenationNode : public ASTNode
{
    public:
        explicit ConcatenationNode(std::vector<std::unique_ptr<ASTNode>> parts);

        std::string label() const override;
        std::vector<const ASTNode*> children() const override;

    private:
        std::vector<std::unique_ptr<ASTNode>> parts_;
};

class AlternationNode : public ASTNode
{
    public:
        explicit AlternationNode(std::vector<std::unique_ptr<ASTNode>> alternatives);

        std::string label() const override;
        std::vector<const ASTNode*> children() const override;

    private:
        std::vector<std::unique_ptr<ASTNode>> alternatives_;
};

class RepetitionNode : public ASTNode
{
    public:
        RepetitionNode(std::unique_ptr<ASTNode> child, RepetitionType type);

        RepetitionType type() const;
        const ASTNode& child() const;
        std::string label() const override;
        std::vector<const ASTNode*> children() const override;

    private:
        std::unique_ptr<ASTNode> child_;
        RepetitionType type_;
};

class GroupNode : public ASTNode
{
    public:
        explicit GroupNode(std::unique_ptr<ASTNode> child);

        const ASTNode& child() const;
        std::string label() const override;
        std::vector<const ASTNode*> children() const override;

    private:
        std::unique_ptr<ASTNode> child_;
};

class CharacterClassNode : public ASTNode
{
    public:
        CharacterClassNode(bool negated, std::vector<CharacterClassItem> items);

        bool negated() const;
        const std::vector<CharacterClassItem>& items() const;
        std::string label() const override;
        std::vector<const ASTNode*> children() const override;

    private:
        bool negated_;
        std::vector<CharacterClassItem> items_;
};

char repetitionSymbol(RepetitionType type);
