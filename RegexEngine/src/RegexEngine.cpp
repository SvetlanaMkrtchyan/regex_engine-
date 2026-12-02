#include "RegexEngine.h"

#include "Lexer.h"
#include "Parser.h"
#include "RegexException.h"
#include "RegexMatcher.h"

RegexEngine::Result RegexEngine::analyze(const std::string& pattern) const
{
    Result result;

    try
    {
        Lexer lexer(pattern);
        result.tokens = lexer.tokenize();

        Parser parser(result.tokens);
        result.ast = parser.parse();

        RegexAnalyzer analyzer;
        result.analysis = analyzer.analyze(*result.ast, pattern);
        result.valid = true;
    }
    catch (const RegexException& error)
    {
        result.valid = false;
        result.errorMessage = error.what();
    }

    return result;
}

RegexEngine::Result RegexEngine::analyzeAndMatch(const std::string& pattern, const std::string& text) const
{
    Result result = analyze(pattern);
    if (!result.valid || result.ast == nullptr)
    {
        return result;
    }

    RegexMatcher matcher;
    result.didMatch = true;
    result.matched = matcher.matches(*result.ast, text);
    return result;
}
