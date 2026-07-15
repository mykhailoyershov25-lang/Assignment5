#pragma once
#include <string>
#include <unordered_map>
#include <vector>
#include "Token.h"

struct CustomFunction {
    std::vector<std::string> argNames;
    std::vector<Token> postfixBody;
};

class Environment {
private:
    std::unordered_map<std::string, double> variables;
    std::unordered_map<std::string, CustomFunction> functions;

public:
    bool defineVariable(const std::string& name, double value);
    double getVariable(const std::string& name) const;

    void defineFunction(const std::string& name, const std::vector<std::string>& argNames, const std::vector<Token>& postfixBody);
    bool isFunction(const std::string& name) const;
    CustomFunction getFunction(const std::string& name) const;
};