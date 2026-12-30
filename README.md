# NeonCompiler

NeonCompiler is the compiler frontend for Neoncode, a statically typed compiled language designed around safe defaults, explicit capabilities, and controlled side effects. A language server is also a project goal, but is not implemented yet.

Neoncode's design includes static typing without type inference, object-oriented programming and generics, reference semantics, explicit mutation and effect annotations, managed concurrency, result values for errors, and C interoperability. It does not use nullable types. For the language design and semantics, see the [Neoncode language specification](https://github.com/Kasp100/Neoncode-docs).


## Current status

This repository is in early development. It contains character and file readers, a lexer, token reader, parser, AST types and printer, and initial semantic analysis components. The command-line program accepts `build` and `analyse` tasks. The `analyse` task runs parsing and prints an AST; `build` is currently a stub. LLVM code generation, a complete compiler pipeline, and a language server are not implemented.


## Build and Run

Requirements: a C++20-capable `g++`, `make`, and a POSIX-like shell environment.

```sh
make
./build analyse path/to/source.neon
./build build path/to/source.neon
```

The executable requires a task followed by at least one source file. `analyse` currently performs frontend analysis; `build` only reaches a placeholder implementation.


## Testing

NeonCompiler uses [doctest](https://github.com/doctest/doctest) for unit testing.

Individual test suites can be built and executed using `make`:

```sh
# All test suites
make test

# Lexer tests
make tests/neon_compiler/lexer

# Parser tests
make tests/neon_compiler/parser

# Token reader tests
make tests/neon_compiler/token_reader
```


## Repository structure

Source folders follow the compiler's module hierarchy. Each module has an `_module.txt` manifest listing its `.cpp` files; the Makefile uses these manifests to choose sources for builds and tests.

|                Path                |                           Purpose                           |
| ---------------------------------- | ----------------------------------------------------------- |
| `main.cpp`                         | Command-line entry point                                    |
| `file_reading/`                    | Opening source files                                        |
| `reading/`                         | Character input and source positions                        |
| `logging/`                         | Logger implementation                                       |
| `neon_compiler/`                   | Compiler orchestration and shared token types               |
| `neon_compiler/lexer/`             | Source text to tokens                                       |
| `neon_compiler/parser/`            | Token parsing and operator handling                         |
| `neon_compiler/ast/`               | AST nodes, visitors, and printer                            |
| `neon_compiler/analysis/`          | Analysis reporting interfaces and console reporter          |
| `neon_compiler/semantic_analyser/` | Initial scope, symbol, and declaration analysis components  |
| `tests/`                           | Component tests, mirroring source paths                     |
| `libs/doctest/`                    | Bundled test framework header                               |
| `docs/`                            | Architecture, compiler design, and roadmap documentation    |
| `build`                            | Compiler executable (after building)                        |

See [CONTRIBUTING.md](CONTRIBUTING.md) for coding and testing workflow, and [docs/architecture.md](docs/architecture.md) for component flow.
