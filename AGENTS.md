# Brief for coding agents


## What is this repository?

This is the repository for the compiler and language server for a custom language.

Technologies:
- C++20 programming language
- `g++` compiler
- `make` for building and testing
- `doctest` testing framework (`libs/doctest/doctest.hpp`)


## Folder structure

- Folder structure follows the module hierarchy.
- Each module has an `_module.txt` manifest listing its source files.
- Each module has its own C++ namespace.


### Tests folder (`/tests`)

- Each test file tests one component of the application.
- The file path of each test file within `/tests` copies the file path of the component within `/`.
- Update the appropriate manifest when adding a `.cpp` file.


## Build, Test, and Development Commands

- `make` builds the default executable as `build` with `g++` and C++20 warnings and sanitisers enabled.
- `make tests/neon_compiler/<component>` builds and runs a test executable using that directory's module manifest. Use the corresponding test directory for parser or token-reader tests.
- `make clean` removes the active build target (`build` by default).

Run commands from the repository root. Test targets run immediately and remove `test_runner` afterward.


## Coding Style & Naming Conventions

Follow the already established conventions:

- Indentation: 4 spaces
- Lines lose or gain at most one indent.
- Do not omit curly braces.
- Do not end a line with opening brackets, but keep both brackets on the same column and increment the indentation between the brackets.
- Keep declarations in the matching component directory.
- Follow current names: lowercase snake_case for files and functions, PascalCase for types, and uppercase names for constants and preprocessor guards.
- Prefer `.hpp` headers, include guards, and namespace-qualified component organisation. Keep compiler warnings clean; the Makefile enables strict conversion and shadow warnings.


## Testing Guidelines

- Work **test-driven** for new behaviour: write tests first, wait for review, then implement the new behaviour.
- Add focused test cases to the relevant `tests/<module>` folder and list any new test source in that directory's `_module.txt`.
- Use the bundled `doctest` framework.
- Test names should describe observable behavior (for example, `"Keywords are parsed correctly"`).
- Follow the AAA testing convention with "Arrange", "Act", and "Assert" comments.
- Run the affected module test target after changes; no separate coverage threshold is configured.


## Commit & Pull Request Guidelines

Commits use short, imperative summaries such as `Fix module_declaration typo` and `Add equality operator to symbol IDs`. Follow that style and keep each commit focused. Pull requests should explain the change and its motivation, identify relevant tests and results, and link an issue when one exists. Include screenshots only for user-facing tooling or documentation changes where visuals help review.
