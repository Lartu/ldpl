# Modules

When a program starts to outgrow one file, give the extra file a name with
`IMPORT`. That name is a *namespace*. It tells LDPL which file you mean when
two files have a procedure or variable with the same name.

Save this as `greetings.ldpl`:

```ldpl
DATA:
    GREETING IS CONSTANT TEXT WITH VALUE "Hello, "

PROCEDURE
    SUB WELCOME RETURNS TEXT
        PARAMETERS:
            name IS TEXT
        PROCEDURE
            RETURN GREETING + name + "!"
    END SUB
```

Save this next to it as `hello.ldpl`:

```ldpl
IMPORT GREETINGS FROM "greetings.ldpl"

PROCEDURE
    PRINT GREETINGS:WELCOME("Ada")
```

Build with `ldpl hello.ldpl` and run `./hello-bin`. You'll see `Hello, Ada!`.
Inside `greetings.ldpl`, the procedure can use `GREETING` directly. In the
main file you would write `GREETINGS:GREETING` to access it.

Put imports before `DATA:` and `PROCEDURE`. LDPL looks for the imported file
relative to the file that imports it. `IMPORT "greetings.ldpl" AS GREETINGS`
is the equivalent file-first form. Any top-level instructions in the imported
file run before the main program's procedure statements.

The same prefix works for types and ordinary calls. If a module named
`LIBRARY` declares a type `Book`, declare a variable as `book IS LIBRARY:Book`.
`CALL LIBRARY:OPEN WITH book` would call a regular procedure named `OPEN`
in that module.

Import names must be unique within a compilation. `INCLUDE` remains available
for intentional textual inclusion without a namespace.
