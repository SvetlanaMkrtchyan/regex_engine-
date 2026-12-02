#pragma once

#include <stdexcept>
#include <string>

class RegexException : public std::runtime_error
{
    public:
        explicit RegexException(const std::string& message)
            : std::runtime_error(message)
        {
        }
};
