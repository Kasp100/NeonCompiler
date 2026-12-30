# Contributing

Thanks for contributing to NeonCompiler. The project is an early C++20 compiler frontend; check the current implementation before assuming a planned language feature is available.

## Requirements

- `g++` with C++20 support
- GNU Make
- A POSIX-like shell


## Build and run

Run commands from the repository root.

```sh
make
./build analyse path/to/source.neon
./build build path/to/source.neon
```

The command line expects a task (`analyse` or `build`) and one or more source files. `analyse` currently lexes and parses inputs and prints the AST. `build` is a placeholder and does not generate executable output.


## Tests

Tests use the bundled doctest framework. Run every suite with:

```sh
make test
```

For a focused run, use the relevant component target:

```sh
make tests/neon_compiler/lexer
make tests/neon_compiler/parser
make tests/neon_compiler/token_reader
```

These targets compile and run a test executable and remove it afterward. The compiler is built with warnings and address/undefined behavior sanitisers enabled. `make clean` removes the default `build` target.


## Test-driven workflow

For new behavior, first add a focused test that describes observable behavior. Keep the test change reviewable before implementing the behavior. Then implement the smallest change that satisfies the test and run the affected component target. Run related targets when a change crosses component boundaries.

Place tests under `tests/` using the matching source component path. Add each new test `.cpp` filename to the test directory's `_module.txt`; source `.cpp` files must likewise be listed in their module manifest.

Use descriptive doctest case names and keep arrange, act, and assert steps clear. Preserve existing test conventions.


## Code conventions

- Use four spaces for indentation and retain the surrounding file's brace and line layout.
- Keep braces even for single-statement branches.
- Use lowercase snake_case for files and functions, PascalCase for types, and uppercase names for constants and include guards.
- Prefer `.hpp` headers, include guards, and the namespace matching the component.
- Place declarations and implementations in their component directories.
- Keep builds warning-clean, especially for conversions and shadowing.
- Update module manifests whenever adding a `.cpp` source or test file.


## Changes and review

Keep changes focused. Commit messages should be short, imperative summaries such as `Fix module_declaration typo`. A change description should explain motivation and list relevant test commands and results. Link an issue when one exists.
