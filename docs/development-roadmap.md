# Development roadmap

This roadmap is a view of likely work areas, not a release schedule. Priorities should follow the language specification and the state of the implementation.


## Current foundation

- Character and file reading with source positions
- Tokenisation and token-reading components
- Parser, operator handling, AST types, and AST printing
- Initial analysis reporting and semantic analysis structures
- Component tests for the lexer, parser, and token reader


## Likely next areas

1. **Stabilise frontend behavior.** Expand lexer and parser coverage around the constructs defined in the language specification, including useful diagnostics and source locations.
2. **Integrate semantic analysis.** Connect declaration, scope, and symbol analysis to parsed programs, then add focused tests for observable diagnostics and valid programs.
3. **Define the build pipeline.** Specify the compiler's intermediate representation and backend boundary before implementing code generation. LLVM integration remains future work.
4. **Improve command-line behavior.** Replace the `build` placeholder with a documented, testable pipeline and clarify error handling and multi-file behavior.
5. **Develop language-server support.** Once frontend stages can provide stable incremental diagnostics and source positions, add protocol and editor integration as a separate component.


## Working principles

- Treat the language specification as the source for intended Neoncode semantics.
- Keep implementation status explicit; planned features are not supported features.
- Add focused tests before implementing new behavior, then run the relevant component targets.
- Keep module manifests and component documentation current as the source tree changes.
