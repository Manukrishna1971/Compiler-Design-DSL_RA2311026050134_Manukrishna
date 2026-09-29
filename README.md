# ⚙️ Custom Domain-Specific Language (DSL) Compiler

<div align="center">

[![C](https://img.shields.io/badge/Language-C99-A8B9CC?style=for-the-badge&logo=c&logoColor=white)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Flex](https://img.shields.io/badge/Lexer-Flex_2.6-00599C?style=for-the-badge)](https://github.com/westes/flex)
[![Bison](https://img.shields.io/badge/Parser-Bison_3.8-orange?style=for-the-badge)](https://www.gnu.org/software/bison/)
[![GCC](https://img.shields.io/badge/Compiler-GCC-green?style=for-the-badge&logo=gnu)](https://gcc.gnu.org/)
[![License](https://img.shields.io/badge/License-MIT-blue?style=for-the-badge)](LICENSE)

**A high-performance Domain-Specific Language compiler frontend featuring lexical analysis, LALR(1) shift-reduce parsing, and Abstract Syntax Tree (AST) construction.**

</div>

---

## 📌 Overview

This project implements a complete compiler pipeline for a custom **Domain-Specific Language (DSL)** designed as part of the Compiler Design curriculum (`RA2311026050134`). 

The pipeline translates source DSL input code into structured Abstract Syntax Trees (ASTs), validating syntax constraints, evaluating operator precedence, and preparing intermediate representations for downstream evaluation or machine code emission.

---

## 🏗️ Compiler Architecture Pipeline

```mermaid
flowchart TD
    A["📜 Source DSL Program (`input.txt`)"] --> B["🔤 Lexical Analyzer (`lexer.l` via Flex)"]
    B -->|"Token Stream (ID, NUMBER, PLUS, MUL, ASSIGN)"| C["🌲 LALR(1) Syntax Analyzer (`parser.y` via Bison)"]
    C -->|"Shift-Reduce Grammar Evaluation"| D["📐 Abstract Syntax Tree Engine (`ast.c`, `ast.h`)"]
    D --> E["📊 Semantic Validation & Symbol Table"]
    E --> F["🖥️ Structured AST Dump & Execution Output"]
```

---

## 🚀 Key Features

- **⚡ Lexical Analysis (`Flex`)**:
  - Scans character streams into atomic tokens (`NUMBER`, `ID`, `PLUS`, `MINUS`, `MUL`, `ASSIGN`, `NEWLINE`).
  - Whitespace and delimiter handling with line tracking for accurate syntax diagnostics.
- **🌲 Syntax & Grammar Analysis (`Bison`)**:
  - Context-Free Grammar (CFG) resolved via deterministic **LALR(1)** shift-reduce parsing.
  - Correct mathematical operator precedence rules (`*` binds tighter than `+` and `-`).
- **📐 Abstract Syntax Tree (AST) Generation**:
  - Dynamically builds tree data structures (`ASTNode`) representing hierarchical program statements and nested arithmetic expressions.
  - Built-in tree traversal routines for AST visualization and memory reclamation.
- **🧪 Comprehensive Test Suite**:
  - Packaged sample test cases verifying assignment operations, precedence grouping, and multi-line script execution.

---

## 📂 Repository Structure

```bash
Compiler-Design-DSL/
├── src/
│   ├── lexer.l           # Flex lexical specifications & regex patterns
│   ├── parser.y          # Bison grammar rules & AST semantic actions
│   ├── ast.h             # AST node structures & interface definitions
│   ├── ast.c             # AST construction, traversal & printer implementation
│   ├── lex.yy.c          # Generated C lexical scanner
│   ├── parser.tab.c      # Generated C parser implementation
│   └── parser.tab.h      # Generated token definitions
├── test/
│   └── input.txt         # Sample DSL input programs
├── output/               # Compilation artifacts & AST dumps
└── README.md
```

---

## 🛠️ Building & Running Locally

### Prerequisites
- **GCC / Clang** C Compiler
- **Flex** (`sudo apt install flex` or via MSYS2 / Homebrew)
- **Bison** (`sudo apt install bison` or via MSYS2 / Homebrew)
- **Make** (optional)

### 1. Compile the DSL Compiler

```bash
# Navigate to source directory
cd src

# Generate parser from grammar
bison -d parser.y

# Generate lexical scanner from rules
flex lexer.l

# Compile all modules with GCC
gcc -o dsl_compiler parser.tab.c lex.yy.c ast.c -lm
```

### 2. Run Test Input

```bash
# Execute against the test input file
./dsl_compiler < ../test/input.txt
```

---

## 📝 Example Grammar & DSL Code

```c
// Variable declarations & assignments
x = 10
y = 20 + 5 * 2
total = (x + y) * 3
```

**Parsed AST Output:**
```text
ASSIGN (x)
└── NUMBER: 10
ASSIGN (y)
└── PLUS
    ├── NUMBER: 20
    └── MUL
        ├── NUMBER: 5
        └── NUMBER: 2
ASSIGN (total)
└── MUL
    ├── PLUS
    │   ├── ID: x
    │   └── ID: y
    └── NUMBER: 3
```

---

## 📄 License

Distributed under the **MIT License**. Author: **Manukrishna** (`RA2311026050134`).
