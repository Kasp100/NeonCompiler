# Agent coding guidelines


## Repository context

NeonCompiler is an early C++20 compiler frontend for Neoncode. The repository currently includes source reading, lexing, parsing, AST support, and initial analysis components. The command-line `analyse` task runs the frontend and prints an AST; `build` is a placeholder. LLVM code generation and language-server functionality are not implemented.

Use the [README](README.md) for the repository map, [CONTRIBUTING.md](CONTRIBUTING.md) for developer workflow, and the documents under `docs/` for architecture and design context. The Neoncode language specification is linked from the README and is the reference for intended language semantics.


## Technologies and layout

- C++20, built with `g++` and `make`.
- Tests use the bundled doctest header at `libs/doctest/doctest.hpp`.
- Source folders follow the module hierarchy. Each module has an `_module.txt` manifest listing its `.cpp` files without the suffix.
- Each component uses its own C++ namespace.
- The `tests/` tree mirrors component paths. Test module manifests list their test and component source files.
- Update the relevant `_module.txt` whenever adding a `.cpp` file.


## Build and test commands

`make` builds the default executable as `build`, with strict warnings and address/undefined behavior sanitisers.

A test target builds and runs `test_runner`, then removes it.


## Test-driven development

For new behavior, write a focused test first and make the expected observable behavior clear. Keep the test change available for review before implementing the behavior. Then implement the smallest change that satisfies it and run the affected test target. Run related targets when a change crosses component boundaries. Do not claim behavior is implemented solely because a type or interface exists.

Use doctest, descriptive test names, and the existing arrange/act/assert style. Put tests in the matching `tests/<module>` folder and update that folder's manifest for new test sources.


## Coding style

- Use four spaces for indentation and follow the surrounding file's layout.
- Do not omit curly braces, including for single-statement branches.
- Keep line indentation changes to one level at a time.
- Do not put an opening bracket at the end of a line; align paired brackets and indent their contents consistently with surrounding code.
- Use lowercase snake_case for files and functions, PascalCase for types, and uppercase names for constants and preprocessor guards.
- Prefer `.hpp` headers, include guards, and namespace-qualified component organization.
- Keep declarations in the matching component directory and compiler warnings clean, especially conversion and shadow warnings.


## Commits and change notes

Keep changes focused. Use short imperative commit summaries, for example `Fix module_declaration typo`. Describe motivation and relevant test commands/results when reporting a change. Link an issue when one exists. Include screenshots only for user-facing tooling or documentation where visuals help review.
