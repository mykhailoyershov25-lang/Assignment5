#include "Environment.h"
#include <iostream>
#include <stdexcept>

bool Environment::defineVariable(const std::string& name, double value) {
    if (variables.count(name) > 0) {
        std::cout << "Error: variable " << name << " is immutable and cannot be redefined!\n";
        return false;
    }
    variables[name] = value;
    return true;
}

double Environment::getVariable(const std::string& name) const {
    if (variables.count(name) == 0) {
        std::cout << "Error: variable " << name << " is not defined!\n";
        return 0;
    }
    return variables.at(name);
}

void Environment::defineFunction(const std::string& name, const std::vector<std::string>& argNames, const std::vector<Token>& postfixBody) {
    if (functions.count(name) > 0) {
        std::cout << "Error: function " << name << " is already defined!\n";
        return;
    }
    functions[name] = {argNames, postfixBody};
}

bool Environment::isFunction(const std::string& name) const {
    return functions.count(name) > 0;
}

CustomFunction Environment::getFunction(const std::string& name) const {
    return functions.at(name);
}