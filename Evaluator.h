#pragma once
#include <vector>
#include <stack>
#include "Token.h"
#include "Environment.h"

class Evaluator {
public:
    double evaluate(const std::vector<Token>& postfix, const Environment& env);
};