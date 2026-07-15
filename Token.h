#pragma once
#include <string>

enum class TokenType {
    Number,
    Identifier,
    Keyword,
    Plus,
    Minus,
    Multiply,
    Divide,
    Assign,
    LParen,
    RParen,
    Comma,
    EndOfFile,
    LBrace,
    RBrace
};

struct Token {
    TokenType type;
    std::string value;
};