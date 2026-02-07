# C Compiler for ARM64

A lightweight, educational C compiler written in C11, targeting the ARM64 architecture (Apple Silicon). This project implements a complete compilation pipeline including lexical analysis, parsing, AST construction, and native assembly generation.

## Features

- **Data Types**: `int`, `char`, `void`
- **Variables**: Global and local scope, initialization support
- **Arrays**: Stack-allocated and global arrays with brace initialization `{...}`
- **Control Structures**: `if`/`else`, `while`, `for`, `break`, `continue`
- **Functions**: Definitions, calls, recursion, and support for >8 arguments (stack passing)
- **Operators**: 
  - Arithmetic: `+`, `-`, `*`, `/`
  - Relational: `<`, `<=`, `>`, `>=`
  - Equality: `==`, `!=`
  - Unary: `-`, `!`
- **I/O**: String literals and support for `printf` (variadic arguments)
- **Comments**: Single-line (`//`) and multi-line (`/* ... */`)

## Project Structure

```
.
├── include/           # Header files
│   ├── ast.h
│   ├── codegen.h
│   ├── common.h
│   ├── lexer.h
│   ├── parser.h
│   ├── symbolTable.h  # Scope management
│   └── token.h
├── src/               # Source files
│   ├── main.c         # Entry point
│   ├── lexer.c        # Tokenizer
│   ├── parser.c       # AST construction
│   ├── codegen.c      # ARM64 assembly generation
│   ├── symbolTable.c  # Symbol table implementation
│   ├── ast.c          # AST node creation
│   └── utils.c        # Helper functions
├── test.c             # Comprehensive test suite
├── CMakeLists.txt     # Build configuration
└── README.md          # Project documentation
```

## Getting Started

### Prerequisites

- A macOS system with Apple Silicon (ARM64)
- `clang` or `gcc` compiler
- `cmake` (optional, for build management)

### Building the Compiler

You can build the project using CMake or directly with Clang/GCC.

#### Using CMake (Recommended)

```bash
mkdir build
cd build
cmake ..
make
```

#### Using Clang directly

```bash
clang -I include src/*.c -o c-compiler
```

## Usage

To compile a C source file into ARM64 assembly:

1. **Generate Assembly**:
   ```bash
   ./c-compiler test.c
   ```
   This produces an `output.s` file containing the ARM64 assembly code.

2. **Assemble and Link**:
   ```bash
   gcc output.s -o my_program
   ```

3. **Run**:
   ```bash
   ./my_program
   ```

## Testing

The project includes a `test.c` file that demonstrates all supported features. To run the full test suite:

```bash
# Build compiler, compile test, assemble, and run
clang -I include src/*.c -o c-compiler && \
./c-compiler test.c && \
gcc output.s -o test_suite && \
./test_suite
```

## Implementation Details

- **Lexer**: Hand-written tokenizer handling keywords, identifiers, literals, and comments.
- **Parser**: Recursive descent parser that builds a struct-based Abstract Syntax Tree (AST).
- **Code Generator**: Generates clean ARM64 assembly, following the AAPCS64 calling convention and handling stack alignment (16-byte).
- **Symbol Table**: Manages nested scopes (global, function, block) and variable stack offsets using a vector-based implementation.

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
