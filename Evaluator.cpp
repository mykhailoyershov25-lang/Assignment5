#include "Evaluator.h"
#include <cmath>
#include <string>
#include <iostream>

double Evaluator::evaluate(const std::vector<Token> &postfix, const Environment &env) {
    std::stack<double> stack;

    for (const Token& token: postfix) {
        if (token.type == TokenType::Number) {
            stack.push(std::stod(token.value));
        }
        else if (token.type == TokenType::Identifier) {
            if (token.value == "max") {
                double b = stack.top();
                stack.pop();
                double a = stack.top();
                stack.pop();
                stack.push(std::fmax(a, b));
            }
            else if (token.value == "min") {
                double b = stack.top();
                stack.pop();
                double a = stack.top();
                stack.pop();
                stack.push(std::fmin(a, b));
            }
            else if (token.value == "pow") {
                double b = stack.top();
                stack.pop();
                double a = stack.top();
                stack.pop();
                stack.push(std::pow(a, b));
            }
            else if (token.value == "abs") {
                double a = stack.top();
                stack.pop();
                stack.push(std::abs(a));
            }
            else if (env.isFunction(token.value)) {
                CustomFunction func = env.getFunction(token.value);
                Environment localEnv = env;

                for (int i = static_cast<int>(func.argNames.size()) - 1; i >= 0; i--) {
                    if (stack.empty()) {
                        std::cout << "Error: not enough arguments for function " << token.value << "\n";
                        return 0;
                    }
                    double argValue = stack.top();
                    stack.pop();
                    localEnv.defineVariable(func.argNames[i], argValue);
                }

                Evaluator localEval;
                double result = localEval.evaluate(func.postfixBody, localEnv);
                stack.push(result);
            }
            else {
                stack.push(env.getVariable(token.value));
            }
        }
        else if (token.type == TokenType::Plus || token.type == TokenType::Minus ||
            token.type == TokenType::Multiply || token.type == TokenType::Divide) {

            double b = stack.top(); stack.pop();
            double a = stack.top(); stack.pop();

            if (token.type == TokenType::Plus) {
                stack.push(a + b);
            }
            else if (token.type == TokenType::Minus) {
                stack.push(a - b);
            }
            else if (token.type == TokenType::Multiply) {
                stack.push(a * b);
            }
            else if (token.type == TokenType::Divide) {
                stack.push(a / b);
            }
        }
        else if (token.type == TokenType::Comma) {
            continue;
        }
    }
    if (!stack.empty()) {
        return stack.top();
    }
    return 0;
}