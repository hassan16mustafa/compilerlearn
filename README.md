# Toycc Compiler

This is a toy compiler written in **C++17**, built with CMake and Ninja. It implements the basic frontend stages of a compiler and generates a simple three-address Intermediate Representation (IR).

## Features

- **Lexing**  
  Converts raw source code into a sequence of tokens (identifiers, numbers, operators, delimiters).

- **Parsing**  
  Recursive-descent parsing that builds an Abstract Syntax Tree (AST) for expressions and assignments.

- **Semantic Analysis**  
  Performs simple checks such as ensuring variables are defined before use.

- **Intermediate Representation (IR)**  
  Emits three-address style IR instructions for arithmetic and assignment.

Example IR:
```

t0 = ADD 1, 2
STORE x, t0
t1 = MUL x, 3
STORE y, t1

```

## Project Structure

```

compilerlearn/
├── CMakeLists.txt
├── include/
│   ├── ast.h
│   ├── token.h
│   ├── lexer.h
│   ├── parser.h
│   ├── semantic.h
│   └── ir.h
├── src/
│   ├── lexer.cpp
│   ├── parser.cpp
│   ├── semantic.cpp
│   ├── ir.cpp
│   └── main.cpp
└── tests/
├── lexer\_tests.cpp
├── parser\_tests.cpp
├── semantic\_tests.cpp
└── ir\_tests.cpp

````

## Build and Run

```bash
# configure the project
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug

# build the project
cmake --build build -j

# run the compiler demo
./build/compilerlearn
````

## Example

**Input Source:**

```c
x = 1 + 2;
y = x * 3;
```

**Output:**

```
Source: x = 1 + 2; y = x * 3;

Tokens:
IDENT "x" (1:1)
EQUALS "=" (1:3)
NUMBER "1" (1:5)
PLUS "+" (1:7)
NUMBER "2" (1:9)
SEMICOLON ";" (1:10)
IDENT "y" (1:12)
EQUALS "=" (1:14)
IDENT "x" (1:16)
STAR "*" (1:18)
NUMBER "3" (1:20)
SEMICOLON ";" (1:21)
EOF "" (1:22)

Parsing succeeded.
Semantic analysis succeeded.

IR:
t0 = ADD 1, 2
STORE x, t0
t1 = MUL x, 3
STORE y, t1
```

## Next Steps

* Extend the parser to support control flow (if, while).
* Add more semantic checks.
* Hook into LLVM for code generation to x86-64.
* Implement basic optimizations.

## License

MIT

