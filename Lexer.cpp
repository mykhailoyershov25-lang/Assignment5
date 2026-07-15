#include "Lexer.h"
#include <cctype>

Lexer::Lexer(const std::string& input) {
    text = input;
    pos = 0;
}

char Lexer::currentChar() {
    if (pos >= text.length()) return '\0';
    return text[pos];
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;

    while (pos < text.length()) {
        char c = currentChar();

        if (std::isspace(c)) {
            pos++;
            continue;
        }

        if (std::isdigit(c)) {
            std::string buffer = "";
            while (pos < text.length() && std::isdigit(currentChar())) {
                buffer += currentChar();
                pos++;
            }
            tokens.push_back({TokenType::Number, buffer});
            continue;
        }

        if (std::isalpha(c)) {
            std::string buffer = "";
            while (pos < text.length() && (std::isalnum(currentChar()) || currentChar() == '$')) {
                buffer += currentChar();
                pos++;
            }

            if (buffer == "var" || buffer == "def") {
                tokens.push_back({TokenType::Keyword, buffer});
            } else {
                tokens.push_back({TokenType::Identifier, buffer});
            }
            continue;
        }

        switch (c) {
            case '+':
                tokens.push_back({TokenType::Plus, "+"});
                pos++;
                break;
            case '-':
                tokens.push_back({TokenType::Minus, "-"});
                pos++;
                break;
            case '*':
                tokens.push_back({TokenType::Multiply, "*"});
                pos++;
                break;
            case '/':
                tokens.push_back({TokenType::Divide, "/"});
                pos++;
                break;
            case '=':
                tokens.push_back({TokenType::Assign, "="});
                pos++;
                break;
            case '(':
                tokens.push_back({TokenType::LParen, "("});
                pos++;
                break;
            case ')':
                tokens.push_back({TokenType::RParen, ")"});
                pos++;
                break;
            case ',':
                tokens.push_back({TokenType::Comma, ","});
                pos++;
                break;
            case '{':
                tokens.push_back({TokenType::LBrace, "{"});
                pos++;
                break;
            case '}':
                tokens.push_back({TokenType::RBrace, "}"});
                pos++;
                break;
            default:
                pos++;
                break;
        }
    }

    tokens.push_back({TokenType::EndOfFile, ""});
    return tokens;
}