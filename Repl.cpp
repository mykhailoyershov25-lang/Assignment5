#include "Repl.h"
#include <iostream>
#include <string>
#include "Lexer.h"
#include "Parser.h"
#include "Evaluator.h"

void Repl::run() {
    std::string input;

    while (true) {
        std::cout << "> ";

        if (!std::getline(std::cin, input)) {
            break;
        }

        if (input == "exit" || input == "quit") {
            break;
        }

        if (input.empty()) {
            continue;
        }
        Lexer lexer(input);
        std::vector<Token> tokens = lexer.tokenize();

        if (tokens.size() > 4 &&  tokens[0].value == "def") {
            std::string funcName = tokens[1].value;
            std::vector<std::string> argNames;

            size_t i = 3;
            while (i < tokens.size() && tokens[i].type != TokenType::RParen) {
                if (tokens[i].type == TokenType::Identifier) {
                    argNames.push_back(tokens[i].value);
                }
                i++;
            }

            i++;

            if (i < tokens.size() && tokens[i].type == TokenType::LBrace) {
                i++;

                std::vector<Token> bodyTokens;
                while (i < tokens.size() && tokens[i].type != TokenType::RBrace && tokens[i].type != TokenType::EndOfFile) {
                    bodyTokens.push_back(tokens[i]);
                    i++;
                }

                Parser parser;
                std::vector<Token> postfixBody = parser.ToPostfix(bodyTokens);

                env.defineFunction(funcName, argNames, postfixBody);
                continue;
            }
        }

        if (tokens.size() >= 4 && tokens[0].value == "var" &&
            tokens[1].type == TokenType::Identifier && tokens[2].type == TokenType::Assign) {

            std::vector<Token> expressionTokens(tokens.begin() + 3, tokens.end());

            Parser parser;
            std::vector<Token> postfix = parser.ToPostfix(expressionTokens);

            Evaluator evaluator;
            double result = evaluator.evaluate(postfix, env);

            if (env.defineVariable(tokens[1].value, result)) {
                std::cout << tokens[1].value << " = " << result << std::endl;
            }
            continue;
            }

        Parser parser;
        std::vector<Token> postfix = parser.ToPostfix(tokens);

        Evaluator evaluator;
        double result = evaluator.evaluate(postfix, env);

        std::cout << result << std::endl;
    }
}