\# DSL Compiler Project



\## Description

A simple Domain-Specific Language (DSL) compiler built using Flex, Bison, and C.



\## Features

\- Lexical Analysis (Flex)

\- Parsing (Bison)

\- AST Construction

\- Semantic Analysis (Symbol Table)

\- Intermediate Code Generation



\## Project Structure

\- src/ → source files

\- test/ → input files

\- output/ → output files

\- docs/ → report



\## How to Run

1\. win\_bison -d parser.y

2\. win\_flex lexer.l

3\. gcc lex.yy.c parser.tab.c ast.c -o compiler

4\. compiler < ..\\test\\input.txt



\## Sample Output

x = 10  

y = 20  

z = 30  

a = 60  

b = 55  

