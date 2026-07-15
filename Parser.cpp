#include "Parser.h"
#include <stdexcept>

int Parser::getPriority(TokenType type) {
    switch (type) {
        case TokenType::Identifier:
            return 4;
        case TokenType::Multiply:
            return 2;
        case TokenType::Divide:
            return 2;
        case TokenType::Plus:
            return 1;
        case TokenType::Minus:
            return 1;
        case TokenType::Comma:
            return -1;
        default:
            return 0;
    }
}

std::vector<Token> Parser::ToPostfix(const std::vector<Token>& tokens) {
    std::vector<Token> result;
    std::stack<Token> operators;

    for (size_t i = 0; i < tokens.size(); i++) {
        const Token& token = tokens[i];

        if (token.type == TokenType::Number) {
            result.push_back(token);
        }
        else if (token.type == TokenType::Identifier) {
            if (i + 1 < tokens.size() && tokens[i+1].type == TokenType::LParen) {
                operators.push(token);
            } else {
                result.push_back(token);
            }
        }
        else if (token.type == TokenType::LParen) {
            operators.push(token);
        }
        else if (token.type == TokenType::RParen) {
            while (!operators.empty() && operators.top().type != TokenType::LParen) {
                result.push_back(operators.top());
                operators.pop();
            }
            if (!operators.empty()) {
                operators.pop();
            }
            if (!operators.empty() && operators.top().type == TokenType::Identifier) {
                result.push_back(operators.top());
                operators.pop();
            }
        }
        else if (token.type == TokenType::Keyword || token.type == TokenType::Assign) {
            operators.push(token);
        }
        else if (token.type == TokenType::EndOfFile) {
            break;
        }
        else {
            while (!operators.empty() && operators.top().type != TokenType::LParen && getPriority(operators.top().type) >= getPriority(token.type)) {
                result.push_back(operators.top());
                operators.pop();
            }
            operators.push(token);
        }
    }
    while (!operators.empty()) {
        result.push_back(operators.top());
        operators.pop();
    }
    return result;
}