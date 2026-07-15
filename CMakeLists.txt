cmake_minimum_required(VERSION 4.2)
project(Assignment5)

set(CMAKE_CXX_STANDARD 20)

add_executable(Assignment5
        main.cpp
        Repl.cpp
        Lexer.cpp
        Environment.cpp
        Parser.cpp
        Evaluator.cpp
)
