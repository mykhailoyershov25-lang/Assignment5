#pragma once
#include <vector>
#include <stack>
#include "Token.h"

class Parser {
private:
    int getPriority(TokenType type);
public:
    std::vector<Token> ToPostfix(const std::vector<Token>& tokens);
};