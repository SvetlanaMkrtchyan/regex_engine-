#include "RegexAnalyzer.h"
#include "RegexEngine.h"
#include "RegexMatcher.h"
#include "Token.h"

#include <iostream>
#include <string>

namespace
{
void printBanner()
{
    std::cout << "========================================\n";
    std::cout << "          REGEX ENGINE\n";
    std::cout << "========================================\n\n";
}

void printTokens(const std::vector<Token>& tokens)
{
    std::cout << "Tokens:\n";
    for (const Token& token : tokens)
    {
        std::cout << "  " << tokenToString(token) << "\n";
    }
    std::cout << "\n";
}

void analyzeRegex(const std::string& pattern)
{
    std::cout << "----------------------------------------\n";
    std::cout << "RESULT\n";
    std::cout << "----------------------------------------\n\n";

    RegexEngine engine;
    RegexEngine::Result result = engine.analyze(pattern);

    if (!result.valid)
    {
        std::cout << "Status: INVALID\n\n";
        std::cout << "Error: " << result.errorMessage << "\n\n";
        std::cout << "----------------------------------------\n";
        return;
    }

    std::cout << "Status: VALID\n\n";
    printTokens(result.tokens);

    RegexAnalyzer analyzer;
    std::cout << analyzer.format(result.analysis, *result.ast);

    std::cout << "Enter text to match (empty to skip):\n> ";
    std::string text;
    if (!std::getline(std::cin, text))
    {
        return;
    }

    if (!text.empty())
    {
        RegexMatcher matcher;
        const bool matched = matcher.matches(*result.ast, text);
        std::cout << "\nMatch: " << (matched ? "YES" : "NO") << "\n";
    }

    std::cout << "----------------------------------------\n";
}

bool askContinue()
{
    std::cout << "\nAnalyze another Regex? (y/n):\n> ";
    std::string answer;
    if (!std::getline(std::cin, answer))
    {
        return false;
    }

    return answer == "y" || answer == "Y" || answer == "yes" || answer == "YES";
}
}

int main()
{
    printBanner();

    bool running = true;
    while (running)
    {
        std::cout << "Enter a regular expression:\n> ";

        std::string pattern;
        if (!std::getline(std::cin, pattern))
        {
            break;
        }

        analyzeRegex(pattern);
        running = askContinue();
        std::cout << "\n";
    }

    std::cout << "Goodbye.\n";
    return 0;
}
