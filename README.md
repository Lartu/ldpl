
<p align="center">
  <img src="images/ldpl-4.0-logo-white-stroke.png" alt="LDPL">
  <br><br>
  <a href="https://github.com/Lartu/ldpl/releases"><img src="https://img.shields.io/badge/LDPL-releases-green" alt="LDPL releases"></a>
  <img src="https://img.shields.io/badge/license-Apache_2.0-orange">
  <a href="https://t.me/ldpllang"><img src="https://img.shields.io/badge/-LDPL_on_Telegram-red?color=blue&logo=telegram&logoColor=white"></a>
</p>

**LDPL** is a general-purpose compiled language with plain-English syntax.
Inspired by the best parts of older languages such as COBOL, LDPL is built
to be expressive, readable, fast, and easy to learn. It comes with UTF-8
text, lists, maps, structures, and modules. You can also extend it with C++.

This checkout follows LDPL 5.2, *Happy Harpymimus*. It includes the compiler,
the handbook, and the [source for the project homepage](website/index.html).

```ldpl
DATA:
    name IS TEXT

PROCEDURE
    DISPLAY "Hello there, what's your name? "
    ACCEPT name
    PRINT "你好, " name "!"
```

## LDPL Philosophy

LDPL is designed to be easy to understand, learn, write, and use, because we believe coding should feel that way.
Most programs build with one command. Statements should read like instructions
you can follow one line at a time, and a statement should mean the same thing
wherever you meet it. The compiler and runtime take care of details
such as building a native executable and representing UTF-8 text.

We know this philosophy can lead to slightly longer source code, more verbose statements, and extra steps to reach a solution — but the goal is to make coding in LDPL simpler, clearer, and more enjoyable than in other languages.

>*"Usually when I'm programming, I feel like I'm in a big fancy jet and there's a lot of turbulence and it's not going well but then all of a sudden it's smooth air again and the drink cart comes along and I get a ginger ale and it's great. But with LDPL, I feel like I'm a cub scout out in the woods with a box of matches and a hatchet and my Scout's Handbook (the LDPL Docs) just exploring and figuring it out as I go. Whenever I run into a problem I just check my handbook and, sure enough, there's a solution right there waiting for me!"*

We want LDPL to be a language you enjoy using, not because it focuses on brevity or follows trends, but because it is reliable, approachable, and helps you get things done with confidence.
LDPL is a language that reassures you that everything will be okay!

## Installing LDPL

On Linux or macOS, you’ll need `make` and a C++11-capable compiler available as
`c++`. From a terminal, run:

```sh
git clone https://github.com/Lartu/ldpl.git
cd ldpl
make PREFIX="$HOME/.local"
make install PREFIX="$HOME/.local"
export PATH="$HOME/.local/bin:$PATH"
ldpl --version
```

This installs LDPL in your own account. If you prefer `/usr/local` and
can write there, run `make` and `make install` without a prefix. Use the
same prefix for both steps, since LDPL looks for its runtime there.

![Contributing Dinosaur](images/tutorial-logo.png)

## Learning LDPL

Start with [your first program](DOCUMENTATION.md#your-first-program), or find a
topic in the [Markdown handbook](DOCUMENTATION.md) and its [plain-text edition](DOCUMENTATION.txt).
Once you’ve tried the greeting, the handbook has complete examples for
[structures](DOCUMENTATION.md#structures), [modules](DOCUMENTATION.md#modules), and
[recovering from errors](DOCUMENTATION.md#safe-error-handling).

![Learning Dinosaur](images/reference-logo.png)

## How to use this compiler

To use the compiler, you must have a C++ compiler installed on your system and ensure it is accessible as `c++` in your PATH.  
The LDPL compiler translates LDPL code into C++ code, which makes this a necessary requirement for it to function.

Once the compiler is set up, write some LDPL source code, for example `source.ldpl`.
Then compile the source code using `ldpl source.ldpl`.
The compiled executable binary will be saved as `source-bin`.

For more information about the compiler, run `ldpl -h` or see the [compiler options](DOCUMENTATION.md#the-ldpl-compiler).

## Contributing to LDPL

There are many ways to contribute to the LDPL project.
You can fix bugs, open issues, write examples, develop software in LDPL, and much more.
Check the [contribution guide](CONTRIBUTING.md) for details.

Most contributions are welcome, even simply telling your friends about LDPL is a valuable way to help.

Contributors are expected to follow the [LDPL Code of Conduct](CODE_OF_CONDUCT.md).
In short: be nice to everyone.

## Community

If you would like to chat with us, join the LDPL community in the [LDPL Programming Language Telegram Group](https://t.me/ldpllang)!  
There is also [r/LDPL](https://reddit.com/r/LDPL) on Reddit.  

You are always welcome to create new LDPL channels on any other platform.

## Getting Help

If you have any questions about the LDPL project, feel free to submit an issue in this repository, visit the [LDPL website](https://www.ldpl-lang.org), or join the community channels mentioned above.
Remember, there are no dumb questions — just ask!

## License

The LDPL Compiler is distributed under the Apache 2.0 License.
All LDPL Dinosaur artwork and logos were created by [Lartu](https://github.com/Lartu) and are released under the Creative Commons Attribution 4.0 International (CC BY 4.0) license.

![Ludiplis](images/ldplsaur.png)
