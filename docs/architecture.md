# Architecture


## Current pipeline

The current executable accepts `build` or `analyse` followed by one or more source paths. It opens each file through `file_reading::FileReader`, wraps the stream in `reading::CharReader`, and passes it to the compiler. `Compiler::read_file` runs the lexer and retains each file's tokens. In the `analyse` task, the compiler creates a parser per file, parses operator and module declarations, then parses the remaining syntax into a shared root AST and prints that tree.

```mermaid
flowchart LR
    CLI[main.cpp] --> FR[file_reading]
    FR --> CR[reading / CharReader]
    CR --> LX[lexer]
    LX --> TK[per-file token storage]
    TK --> PA[parser]
    PA --> AST[AST]
    AST --> PR[AST printer]
```

The `build` task currently calls a placeholder method. It does not generate machine code. A language server is not present in the current source tree.


## Components

- `file_reading/` opens source files and reports file access errors.
- `reading/` provides character input and source position tracking.
- `logging/` provides diagnostics and other logged messages.
- `neon_compiler/lexer/` converts character input into tokens and tokenisation errors.
- `neon_compiler/parser/` consumes token streams, handles operators, and constructs syntax structures.
- `neon_compiler/ast/` contains AST types, visitor interfaces, and the AST printer.
- `neon_compiler/analysis/` defines analysis reporting and a console implementation.
- `neon_compiler/semantic_analyser/` contains early scope, symbol, and declaration analysis types.
- `tests/` mirrors component paths and holds component-focused tests.


## Module manifests

Each source module has an `_module.txt` file listing source basenames without the `.cpp` suffix. The Makefile combines selected manifests to build the executable. Test directories have their own manifests selecting the component sources and test files needed by that test target. Keep manifests in sync when adding source files.


## Current limits

The repository is a frontend under development. The command-line `analyse` path is the most complete visible pipeline. The presence of semantic analysis interfaces and types does not mean all semantic checks are integrated into the compiler. LLVM code generation and language-server functionality are future work.
