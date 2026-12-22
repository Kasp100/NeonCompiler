# Compiler design


## Language design context

Neoncode is intended to be a statically typed, compiled, object-oriented language with explicit mutation and effect controls. Its design includes generics, reference semantics, managed concurrency, result values for errors, and C interoperability. The full language design is maintained in the [Neoncode language specification](https://github.com/Kasp100/Neoncode-docs); this document describes how the repository is currently organised and what is not yet implemented.


## Implemented frontend pieces

The command-line entry point selects a `build` or `analyse` task and reads one or more files. The compiler stores token streams by filename. The lexer reports tokens and tokenisation errors with source positions. The parser has operator handling and builds AST structures. The AST visitor interface and printer provide a way to traverse and display the result. Reporting interfaces and initial semantic analysis types also exist.

The current analysis sequence is:

1. Read each file and tokenise it.
2. Create a parser for each file.
3. Parse operator and module declarations.
4. Parse file contents using the operator table.
5. Print the root AST.

`build` currently logs a placeholder message. There is no LLVM integration or generated executable output in this repository yet. The semantic analyser components are early building blocks, not evidence that the full language's type, ownership, effect, or concurrency rules are enforced.


## Design direction

The broader goal is a compiler and language server for Neoncode. As the frontend grows, implementation should keep source locations available through diagnostics, establish clear boundaries between syntax construction and semantic checks, and make compiler stages independently testable. The language specification remains authoritative for intended language semantics; repository code and tests define what is implemented today.


## Tests as behavior definitions

Component tests live under `tests/` and use doctest. Lexer, parser, and token-reader targets can be built and run independently through Make. New behavior should start with a focused test, then be implemented and verified using its affected target. See [CONTRIBUTING.md](../CONTRIBUTING.md) for the workflow and commands.
