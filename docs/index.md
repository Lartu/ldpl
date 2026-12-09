# LDPL Docs

## Introduction

Hello there! LDPL is a small, compiled language that borrows the plain-English
style of COBOL. You can start with a few lines and build up to programs with
several files. This handbook follows the 5.2 development version in this
repository.

New here? Try the greeting below. Looking for a particular statement? The
contents will take you to the right chapter.

![Ludiplis with the LDPL handbook](../images/reference-logo.png)

The LDPL community put this handbook together to teach the language and
describe how it works. Corrections and questions are welcome. See the
[contributor guide](../CONTRIBUTING.md) if you'd like to help.

## Your first program

Save this as `hello.ldpl`. The `DATA:` section gives a name to a piece of
information. The `PROCEDURE` section tells LDPL what to do with it.

```ldpl
DATA:
    name IS TEXT

PROCEDURE
    DISPLAY "What's your name? "
    ACCEPT name
    PRINT "你好, " name "!"
```

Open a terminal in the directory where you saved the file and run these two
commands. If you still need to install LDPL, see the [installation guide](../README.md#installing-ldpl).

```sh
ldpl hello.ldpl
./hello-bin
```

Type your name and press Enter. `DISPLAY` leaves the cursor on the same line
for your answer, and `PRINT` moves to a new line after the greeting. Try changing
the greeting to something you would say.

If the terminal says it cannot find `ldpl`, check that the directory where you
installed it is on your `PATH`. If LDPL gives you a file and line number, open
that line first and compare it with the example.

## The LDPL compiler

LDPL turns source code into C++ and calls a compiler named `c++` to build a
native executable. You need that C++11-capable compiler on your `PATH` whenever
you build an LDPL program. A regular build needs only `ldpl hello.ldpl`.

- `-o=hello` names the executable `hello`.
- `-r` prints the generated C++ without building an executable.
- `-c` reads LDPL source from standard input.
- `-i=file.ldpl` adds an LDPL source file. For projects with several files,
  prefer `IMPORT` in the source.
- `-i=file.cpp` includes a C++ extension. You can also use `EXTENSION` in
  the source.
- `-f=-lSDL2` passes an option to the C++ compiler. Use `FLAG` to keep the
  option in the source.
- `-n` or `--non-static` disables the default static C++ runtime linking
  on builds that support the switch, such as Linux.
- `-v` or `--version` shows the version and release name. Rawrrr!
- `-h` or `--help` lists the compiler’s options.

Use `.ldpl` for LDPL source files. The compiler also recognizes the older
`.lsc` extension when loading additional LDPL files.

## Reading older LDPL programs

If an older program puts the result variable at the end of a statement,
move it to the front. That way you can scan a line and see right away
where the answer will land. The compiler can suggest the new spelling.

| Older code | How to write it now |
| --- | --- |
| `ADD price AND tax IN total` | `IN total ADD price AND tax` |
| `STORE "Hello!" IN greeting` | `IN greeting STORE "Hello!"` |
| `COPY guest TO backup` | `IN backup COPY guest` |
| `FIND "cat" IN animals INTO position` | `IN position FIND "cat" IN animals` |
| `JOIN first AND last IN name` | `IN name JOIN first last` |
