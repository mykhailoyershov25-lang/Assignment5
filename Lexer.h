#pragma once
#include <string>
#include <vector>
#include "Token.h"

class Lexer {
private:
    std::string text;
    size_t pos;
    char currentChar();

public:
    Lexer(const std::string& input);
    std::vector<Token> tokenize();
};