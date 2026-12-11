# My pl0 compiler

> written in c

## About

This project is a bottom up parser of Pl0 using flex and bison and C. The machine
code generated is a special virtual machine code for the runtime of a professor
at the HTW Dresden. See [this perfect](./CompilerInt_APL.pdf) for details.

It was built not to be perfect, but to have the key Ideas of a compiler represented.
So there might be more redundancies here and there or even too little.
Some features were not implemented because it was not in scope. Honorable mentions can be found in [Extension points](#extension-points)

## How to build and run

```
make compile_beleg
./bin/s87568_cpl032 input_file.pl0
```

Running `make` inside the root dir will build and run the project.
The interpreter mode is started. But your Pl0 programs have to be on one line,
since it reads and parses each line.

After build, the executable is in  `bin/s87568_cpl032`. It accepts one optional
arg, which is interpreted as a Pl0 file to be compiled.

The interpreter generates out.cl0 on every line read if it was valid pl0.
The compilation of a file writes the .cl0 file with the same base name as the
input file right next to the input file location.

To actually run the generated .cl0 file, you need the runtime which understands .cl0.

## Extension points

- Better compiler errors with line numbers
- Another primitive Type
- Warning to user that a variable was not assigned before its use in an expression!!
- Let the interpreter run longer than just after every enter, so the user can type out more.
- Comments
- Arrays
- locic condition chaining with and/or/not
- else for if
- variable shadowing allow

## Codebase structure

`lexer.l` and `grammar.y` are the core files. With `grammar.y` defining tokens,
grammar rules and actions and `lexer.l` defining what matches what token.
The actions inside `grammar.y` build the abstract syntax tree. The structs for this
tree have been separated in different files (`variable.h`, `statement.h`, `procedure.h`,...).
The result of a successful build of the AST is the Program defined in `program.h/.c`.

This is passed into the monolithic `semantic_static_analysis.h/.c`. This runs
typechecks (even though there is only INT at the moment) and other semantic checks,
like whether identifiers are actually in scope. On passing all type checks, it
returns the symbol table of the program. That serves as a quick lookup for information of
identifiers for variables and procedures.

Together, the Program and the SymbolTable are used to generate the Pl0 machine code.
This is defined in `code_gen.h/.c`. The machine code is defined in `code.h`.

Last but not least, the main function is defined in `grammar.y` where it just
delegates to `parser.h/.c`. It accepts one commandline argument
which is interpreted as a file to be compiled.
If none are given it reads from stdin and compiles each line submitted.

## tests

Not automatic unfortunately. But alot of pl0 scripts can be tried out by using `make test_*`.

## Issues

- The order of which the variable will be checked for whether it is local, global or main should be main? local? else global. That way main wins over local which is what the cpl032 compiler of Professor Beck does.
