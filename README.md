# Quetzal-Compiler

A compiler for the Quetzal language implemented in C.
Includes lexer and LR(1) parser 

## Requirements for usage
- GCC or Clang (C11 Support)
- Make

## Build instructions
From the project root run:

``
make
``

**NOTE**: In case of using clang, change in ``Makefile``:

``
CC= clang
``

This will generate the executable: ``./compiler``

For executing it requires 2 arguments: the .quetzal file to be analyzed and the .csv file containing the LR(1) table. Example:

``
./compiler ./examples/001_hello.quetzal ./table/SyntacticTableLR\(1\)\(Hoja1\).csv   
``

## Cleaning
To remove compiled files:

``
make clean
``

## Project structure
````
- examples/
    - ... (quetzal files)
- lexer/
    - lexer.c
    - lexer.h
    - token.h
- parser/
    - grammar.h
    - grammar.c
    - parser.h
    - parcer.c
    - table.h
    - table.c
````

## Limitations
- No semantic analysis or code generation yet (syntax validation only)
- Error recovery is minimal (stops at first syntax error)

## Author
Dulce Bucio
B.S. Computer Science and Technology — Tecnológico de Monterrey
