cmake_minimum_required(VERSION 3.16)
project(compilerlearn LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

# main compiler binary
add_executable(compilerlearn
        src/main.cpp
        src/lexer.cpp
        src/parser.cpp
        src/semantic.cpp
        src/ir.cpp
)

target_include_directories(compilerlearn PRIVATE include)

# lexer tests
add_executable(lexer_tests
        tests/lexer_tests.cpp
        src/lexer.cpp
)
target_include_directories(lexer_tests PRIVATE include)
add_test(NAME LexerTests COMMAND lexer_tests)

# parser tests
add_executable(parser_tests
        tests/parser_tests.cpp
        src/lexer.cpp
        src/parser.cpp
)
target_include_directories(parser_tests PRIVATE include)
add_test(NAME ParserTests COMMAND parser_tests)

# semantic tests
add_executable(semantic_tests
        tests/semantic_tests.cpp
        src/lexer.cpp
        src/parser.cpp
        src/semantic.cpp
)
target_include_directories(semantic_tests PRIVATE include)
add_test(NAME SemanticTests COMMAND semantic_tests)

# IR tests
add_executable(ir_tests
        tests/ir_tests.cpp
        src/lexer.cpp
        src/parser.cpp
        src/semantic.cpp
        src/ir.cpp
)
target_include_directories(ir_tests PRIVATE include)
add_test(NAME IRTests COMMAND ir_tests)
