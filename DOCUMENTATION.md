# LDPL Documentation
Complete single-file language guide and reference.

This file is generated from the chapters in `docs/`. Run `docs/build-single-file.sh` after editing a chapter, then run `docs/build-text-file.rb` to refresh the plain-text edition.

## Contents

- [Introduction and compiler](#introduction)
- [Source code structure](#ldpl-source-code-structure)
- [Naming](#naming)
- [Data and variables](#data-and-variables)
- [Constants](#constants)
- [Structures](#structures)
- [Procedures](#procedures)
- [Expressions and returning sub-procedures](#expressions-and-returning-sub-procedures)
- [Control flow](#control-flow-statements)
- [Modules](#modules)
- [Input and output](#input-and-output)
- [Text operations](#text-operations)
- [Arithmetic](#arithmetic)
- [Lists](#lists)
- [Maps](#maps)
- [Time](#time)
- [Safe error handling](#safe-error-handling)
- [C++ extensions](#c-extensions)

## Introduction

The **LDPL Community** has compiled this document with the desire to teach
and standardize the **LDPL** programming language. This document contains the
specification for the **LDPL** programming language, as well as explanations,
instructions and examples for every feature included in it.

![LDPL](https://raw.githubusercontent.com/Lartu/ldpl/master/images/reference-logo.png)

Feedback, corrections and suggestions are welcome, both on the main
[LDPL repository](https://github.com/Lartu/ldpl)
or by e-mail to [martin@ldpl-lang.org](mailto:martin@ldpl-lang.org).
You can join the LDPL community at [r/ldpl](https://reddit.com/r/ldpl)
or via IRC on irc.freenode.net channel #ldpl.

The source code for this documentation is available in the LDPL repository.

## About LDPL

**LDPL** is a powerful compiled programming language designed from the
ground up to be expressive, readable, fast and easy to learn. It mimics plain
English, in the likeness of the good parts of older programming languages like
COBOL, with the desire that it can be understood by anybody. LDPL was designed
to run on Unix systems, including AMD-64 Linux, macOS, ARMv8 Linux, Android
Termux and both Intel and PowerPC OS X (tested from Tiger 10.4 onwards).
It even supports UTF-8 out of the box.

    :::ldpl
    # LDPL 'Hello World' example

    data:
    name is text # Your name will go here.

    procedure:
    display "Hello World!" lf "What's your name? "
    accept name
    display "你好, " name ", welcome to LDPL!" lf

LDPL also aims to suppress unreadable code and redundancy by only having one
way of doing anything. What a command does should never overlap with the
purpose of another command and, as such, every LDPL command does one and only
one thing. Every line is a step further towards the completion of an algorithm,
no more, no less.

## The LDPL Compiler

To use LDPL, you should first download or compile the LDPL compiler.
For more information on how to do that, read the
[*How to install LDPL* section](https://github.com/Lartu/ldpl#-how-to-install-ldpl)
on the LDPL Readme.

To use the compiler, you must have a C++ compiler already installed on your
system and have mapped it to `c++`, found on your PATH. The LDPL Compiler
compiles LDPL code to C++ code and thus this is a requirement for it to work.

Once the compiler is set up, go write some LDPL source code, say `source.ldpl`.
Then compile the source code using `ldpl source.ldpl`. The compiled, executable
binary file will be saved as `source-bin`. Done!

### Compiler Switches

To use the LDPL compiler, the syntax is as follows:

    ldpl [-i='<included file>']... <source file>|-c
         [-o='<output name>'|-r] [-f='<c++ flag>']... [-n]
    ldpl [-v|-h]

The `-f` flag can be used to pass extra options to the `c++` compiler when. For
example, `-f=-lSDL` could be used to link against SDL. The `flag` statement can
also be used as well (`flag "-lSDL"`) and its use is recommended. More on this
later.

By using `-r` you can just compile your project and print the C++ representation
for that code.

You can set the filename for the compiled binary with the `-o` flag. For
example, if you want to name your program "dog", you could compile it with
`ldpl -o=dog main.ldpl`.

On Linux platforms, LDPL builds static binaries by default. If you want to
build non-static ones use the `-ns` flag.

The `-c` flag tells LDPL to accept source code from the standard input.


You can import extra files and extensions to your LDPL compilation by using the
`-i=` flag. Extensions can be imported by passing `.o`, `.a`, or `.cpp` files
to this flag; see the Extensions section for more information. The use of the
`INCLUDE` statement is preferred.

`-v` and `--version` print out version info and release details.

`-h` and `--help` print this list of options.

## File Extensions

The preferred file extension for LDPL source files is **'.ldpl'**.
The extension **'.lsc'** (LDPL Source File) should also be accepted in case
the preferred extension couldn't be used for any reason.

!!! tip
    File extensions are important: they help editors to recognize what language
    your source code is written in and they tell the LDPL compiler how to treat
    your files.

## License

This LDPL Compiler is distributed under the Apache 2.0 License.
All LDPL Dinosaur logos were created by [Lartu](https://lartu.net) and are
released under a Creative Commons Attribution 4.0 International (CC BY 4.0)
license. This documentation is released under the Apache 2.0 License.



---

# LDPL Source Code Structure

## Case Sensitivity

LDPL is a **case-insensitive** language. This means that variables and statements
that consist of the same characters are understood to be the same variable
or statement regardless of their case. For example, in other languages the
variables `foo` and `FOO` would represent two different variables, but in
LDPL they are **the same one**. This same thing happens with statements. For
LDPL it's the same if you write `display` or `dIsPlAy` (but please don't do so).

!!! warning
    LDPL is case-insensitive only for latin A-z characters. Accented characters and
    non-ASCII letters will be matched in a case-insensitive manner. Depending
    on the LDPL implementation, `ááá` and `ÁÁÁ` may not represent the same
    identifier. It is good practice to write your code in a single case and
    always call your variables and functions by the exact name used when
    declaring them.

## Comments
Comments in LDPL are denoted with a hash symbol ('#') and can be placed both
on their own line or at the end of a line that already contains a statement.
Everything after the hash is considered to be part of the comment and,
therefore, not executed.

    :::ldpl
    data:
        # This won't be executed
        # This won't be either
    procedure:
        # This line won't be interpreted

## Data and Procedure Sections
LDPL was designed to be a rigidly structured programming
language and, as such, variable declarations and the remaining code procedures
are separated into two different, mutually exclusive sections within every
source file: the `data:` section and the `procedure:` section.

    :::ldpl
    data:
        # Variables go here
    procedure:
        # The rest of the code goes here

Variable declarations should be placed within the **data** section, while the
rest of the code should be placed inside the **procedure** section. Further
sub-procedures should be placed also within the **procedure** section, inside their
own **sub-procedure** subsections.

The **data** section may be obviated if no variables are used.

If your project consists of multiple LDPL source files, each file must have its
own data and procedure sections.

!!! tip
    When writing `DATA:`, `PROCEDURE:`, `PARAMETERS:` and `LOCAL DATA:`, you can
    also use the synonyms `-- DATA --`, `-- PROCEDURE --`, `-- PARAMETERS --` and
    `-- LOCAL DATA --`.

## Including More Source Files

You can import other LDPL source files to your LDPL source by using the
**include** statement. For example, say you have two sources:

    :::ldpl
    # This is 'firstSource.ldpl'
    procedure:
        call someSubprocedure

and

    :::ldpl
    # This is 'includedFile.ldpl'
    procedure:
        sub someSubprocedure
            display "Hi there!"
        end sub

You can import the second source into the first one in order to create one
big source file like this:

    :::ldpl
    # This is 'firstSource.ldpl'
    include "includedFile.ldpl"
    procedure:
        call someSubprocedure

When you run the code above, it will print

    :::text
    Hi there!

using the sub-procedure `someSubprocedure` included from the second file.

The location where the included files are searched for is relative to the file
that includes them. You may include as many files as you like.

The `include` statement can only be used **before** the **data** section.

## C++ Extensions

LDPL source code can be extended using **C++ Extensions**, C++ source files
that can be compiled along the C++ source code generated by the LDPL compiler.
While these are explained in greater detail in their respective section of
this document, two statements are relevant to this part of the documentation:
the `flag` and `extension` statements.

## C++ Compiler Flags

When writing C++ code, you may need to pass some flags to the C++ compiler.
Say, for example, you are writing something using the SDL Library. When
trying to compile your code, you will need to pass the flag `-lSDL` to your
C++ compiler. This same thing can be achieved under LDPL by using the `flag`
statement.

Following the example above, if you want to pass the flag `-lSDL` to the C++
compiler that compiles the code generated by the LDPL compiler from your LDPL
source code, you may do this:

    :::ldpl
    flag "-lSDL"
    flag "-fpermissive" # you can pass as many flags as you want
    data:
        #...
    procedure:
        #...

Often, different operating systems require different flags. In those cases,
you can restrict the `flag` statement to a particular OS:

    :::ldpl
    flag "-O3"
    flag linux "-lncursesw"
    flag macos "-lncurses"
    flag macos "-D_XOPEN_SOURCE_EXTENDED" # multiple flags per OS are permitted
    data:
        #...
    procedure:
        #...

!!! tip
    LDPL officially supports the following operating systems:

    - Linux
    - MacOS
    - Android

    And includes experimental support for these fine systems:

    - BSD
    - Emscripten

The `flag` statement can only be used **before** the **data** section.

## C++ Extension Including

Extensions are C++ source files that you can compile along your LDPL source
in order to extend the language, as stated above. If you want to include an
extension, you may use the `extension` statement. For example:

    :::ldpl
    extension "someDirectory/someFile.cpp"
    flag "-O3"
    data:
        #...
    procedure:
        #...

The `extension` statement can only be used **before** the **data** section.








---

# Naming

## Identifier Naming Schemes

Variables and sub-procedure names follow the same naming rules. Their names
can't be empty and may consist of any character with few exceptions \(listed
below\). Like statements, variable and sub-procedure names in LDPL are not case
sensitive.

* Variable and sub-procedure names cannot contain the character `:`, as it is
used for **map** and **list** accesses.
* Variable and sub-procedure names cannot contain the character `"`, as it is
used to delimit strings.
* Variable and sub-procedure names cannot contain spaces.
* Variable and sub-procedure names cannot be valid numbers \(they may contain
numbers, though\).
* Variable and sub-procedure names cannot contain the character `(` nor the
character `)` as these characters are used in mathematical expressions.
* Variables and sub-procedures cannot be called `CRLF`, as it is internally
turned into `"\r\n"`.
* Variables and sub-procedures cannot be called `LF`, as it is internally
turned into `"\r\n"`.
* Variables and sub-procedures cannot be called `+` nor `-` nor `*` nor `/` as
these characters are used in mathematical expressions.


!!!warning
    External Identifiers follow different naming rules. Please check the
    **External Identifier Naming Scheme** section for more information.

## Label Naming Schemes

Labels are identifiers used alongside the `label` statement.
Labels in LDPL may not be empty strings and may contain any character except spaces and
`"` (double quotes). Labels cannot be named `CRLF` nor `LF` for the same reasons explained in
the section above.

## External Identifier Naming Schemes

!!!hint
    This section talks about identifier naming schemes for **C++ Extensions**. If
    you have not read the section on C++ Extensions yet, ignore this and then come
    back later.

All C++ variables and functions accessible to LDPL programs may contain only
`A-Z`, `0-9`, and the `_` character in their names. All other characters used
on the LDPL side to reference a variable or function will get converted to an
underscore (`_`) or, if it's a letter, capitalized.

For example:

| LDPL Identifier | Result When Converted to a C++ Identifier |
| :--- | :--- |
| window.rows | WINDOW\_ROWS |
| HTTP/get | HTTP\_GET |
| SDL/Font.new | SDL\_FONT\_NEW |
| sdl.font-new | SDL\_FONT\_NEW |
| NAME | NAME |
| version\_number | VERSION\_NUMBER |

!!!warning
    Note that this conversion scheme may cause collisions.
    All of the following LDPL variables will be converted to `ONE_TWO:`

    * `One-Two`
    * `one.two`
    * `one/two`
    * `OnE-TWO`

---

# Data and variables

## The Data Section

The **data** section is where global variables are declared (you can use them
anywhere in your program). If no variables are declared, the data section can
be skipped altogether.

The data section is defined and preceded by the `data:` keyword.
An empty data section looks like this:

    :::ldpl
    data:

On every line within the data section (that is, on every line after the `data:`
keyword and before the `procedure` keyword) one and only one variable can be
declared.

The syntax for declaring a variable in LDPL is:

    :::ldpl
    variable-name is data-type

**Variable naming schemes** and **data types** will be explained later on this
document.

A data section cannot contain anything but variable declarations, comments and
empty lines. An example data section may end up looking like this:

    :::ldpl
    data: # this is an example data section
        foo is number
        bar is text map

        # foobar is my number list
        foobar is number list

## Variable Data Types

LDPL natively supports the scalar **number** and **text** data types. It also
supports containers of said scalar types: **maps** and **lists**, combined in
any way.

Variables may be declared, as stated above, using the syntax:

    :::ldpl
    variable-name is data-type

within the data section. The name of a data type is composed of either a scalar
data type name (**number** or **text**) or a container type plus one or more
scalar or container type names. For example:

    :::ldpl
    foo is number
    bar is text
    foobar is map of lists of text

In the case above, **foobar** is a **map of lists of text values**.

### The Number Data Type

The **number** data type, as its name suggests, depicts numeric values.
It's recommended that it be represented internally as a binary64
double-precision floating-point format number as defined by the IEEE 754.

Both variables and numeric constants can be members of the number type.

Valid number literals must begin with a decimal value (for example 5 or 0.12,
.12 wouldn't be a valid number) and may be preceded by a minus sign for
negative numbers (-5, -567.912). Numbers may not be preceded by a plus sign
(+5 is not a valid number literal). The literal -0 is implicitly transformed
into 0.

    :::ldpl
    -231897.123 # is an example number

### The Text Data Type

The **text** data type, as its name suggests, represents alphanumeric strings.
In the interest of supporting as many locales as possible, texts should be utf-8
encoded to be compatible with Unicode. A text maximum length for text values is
explicitly not defined and it should be limited only by the amount of available
memory on the system. Strings in LDPL are enclosed between two "quotes".

    :::ldpl
    "This is an example string!"

LDPL strings may contain multiple escape sequences / control characters in
them. Each escape sequence counts as only one character. The available escape
sequences are:

 * `\a` = alert (bell)
 * `\b` = backspace
 * `\t` = horizontal tab
 * `\n` = newline / line feed
 * `\v` = vertical tab
 * `\f` = form feed
 * `\r` = carriage return
 * `\e` = non-standard GCC escape
 * `\0` = null byte
 * `\\` = \ character
 * `\"` = " character

For example, the string `"hello,\nworld"` will be displayed as

    :::text
    hello,
    world

when printed to the console.

### The List Data Type

The **list** data type is a collection of number or text values, or containers
of possibly more containers of said types. Values can be pushed to lists and
then be accessed and modified using the `:` operator. List indexes consist of
integer numbers. The first index of a list is index 0, and the rest count up to
the length of the list minus one.

Lists, as collections of number or text values (or collections of said types),
can only have one defined type at any given time: text or number. A single list
is not capable of storing both numeric and alphanumeric values.

    :::ldpl
    data:
        foo is number list # This is a list

    procedure:
        push 10 to foo
        display foo:0 lf

!!!note
    The `display` statement prints values to the screen. While it will be
    explained in more detail later, the line

        :::python
        `display foo:0 lf`

    prints
    the value of `foo:0` (the index `0` of the list `foo`) followed by
    a line break (`lf`).

In most other languages, you may have to declare a list and specify how many
elements or components it contains. In such languages, the declaration causes a
contiguous block of memory to be allocated for that many elements. LDPL lists,
however, are different: they are dynamic. This means that you can store as many
values as you want in a single list without fear of running out of place (of
course, this is limited by the memory allocated by your operating system for
your LDPL program).

Suppose you store the values `"hi"`, `"there"`, `"I love"` and
`"LDPL, it's great!"` in a `text list`, in that particular order. Then the
contents of the list and the **index** associated with each **element** will be

| Index | Element |
| :---: | :---: |
| 0 | `"hi"` |
| 1 | `"there"` |
| 2 | `"I love"` |
| 3 | `"LDPL, it's great!"` |

We have shown the pairs in order because their order is relevant: if you added
a new element to the list, it would be inserted after the last element, thus
being associated with index `4`.

To add values to a list, you must first push them to the list. For example,
if you want to add the numbers `10`, `20` and `30` to a `number list`, your
code should look like this:

    :::ldpl
    data:
      myList is number list
    procedure:
      push 10 to myList # 10 is stored in index 0 of myList
      push 20 to myList # 20 is stored in index 1 of myList
      push 30 to myList # 30 is stored in index 2 of myList


Values in lists can be stored and accessed just like any other variable
(see the **store - in** statement for further details) using the `:` operator.
This operator indicates what index of the list we are writing to or reading
from. Here we declare a `number list` and store the values `5` and `-10.2` in
it, and then replace the number `5` by the number `890`:

    :::ldpl
    data:
      myList is number list
    procedure:
      push 5 to myList
      # 5 is stored in index 0 of myList
      push -10.2 to myList
      # -10.2 is stored in index 1 of myList
      store 890 in myList:0
      # We store 890 in index 0 of myList, thus replacing the 5

!!!note
    The `push` statement adds a value at the end of a list. Also, the `store
    - in` statement stores a value in a variable. These two statements will
    be explained in more detail in their respective sections of this document.

Please note that as a list is **variable** that's a collection of values, a
single index of a list is a variable in itself. This means that any subindex
of a list that resolves to a scalar value be used in any position where you
could use a variable of the same type of that value. So, if you have something
like this:

```ldpl
store <number-variable or number> in <number-variable>
```

You could use a `number list` with a defined sub-index \(for example, in the
example above, `myList:0`\) where it says number-var, just like in
the `store - in` examples in the code extracts above.

In the **list statements** section, you'll find a collection of statements that
can be used to work with lists.

### The Map Data Type

The **map** data type is a collection of number or text values. Maps
superficially resemble lists but with fundamental differences. The biggest one
is that any number or string in LDPL may be used as an array index, not just
consecutive integers. Also, values in maps have no order.

    :::python
    data:
        foo is number map # This is a map

    procedure:
        store 19 in foo:"hi there!"
        display foo:"hi there!" lf

Maps, as collections of number or text values (or collections of said types),
can only have one defined type at any given time: text or number. A single map
is not capable of storing both numeric and alphanumeric values.

Unlike lists, maps are **associative**. This means that each map is a
collection of pairs: a key and its corresponding element. For example,
you could have a `number map` with the following contents:

| Key | Element |
| :---: | :---: |
| 4 | 30 |
| 2 | 10 |
| "Hi there!" | -56.3 |
| "99ldplrocks89" | 0 |

We have shown the pairs in jumbled order because their order is irrelevant.
One advantage of maps is that new pairs can be added at any time. maps can be
sparse: they can have missing keys \(say for example you have keys 1 and 5, but
don't have keys 2, 3 and 4\). Another consequence of maps is that the keys
don't necessarily have to be positive integers. Any number, or even a string,
can be a key.

Values in maps can be stored and accessed just like any other variable
(see the **store - in** statement for further details) using the `:` operator.
This operator indicates what key of the map we are writing to or reading from.
Here we declare a `number map` and store the values `5` and `-10.2` in the
keys `1` and `5`, respectively.

    :::ldpl
    data:
      myMap is number map
    procedure:
      store 5 in myMap:1 #Stores 5 in key 1 of myMap
      store -10.2 in myMap:5 #Stores -10.2 in key 5 of myMap

As stated before, map keys don't always have to be constant numbers.
They can also be number variables, text and text variables, or even sub-indexes
of lists or elements from other maps. For example:

    :::ldpl
    data:
      myMap is number map
      myOtherMap is number map
      myVar is number

    procedure:
      store 17 in myVar
      store 1 in myMap:"hello"
      #Stores 1 in key "hello" of myMap
      store 7 in myMap:myVar
      #Stores 7 in a key equal to the current value of myVar
      store 3 in myMap:myOtherMap:4
      #Stores 3 in a key of equal value to the key of myMap with value equal to
      #key 4 of myOtherMap

In fact, when you use a number value as a subindex for a map, it is silently
casted into a text value. For example, `myMap:1` will be interpreted \(an thus,
the same\) as `myMap:"1"`.

Please note that as a map is **variable** that's a collection of values,
a single key of a map is a variable in itself. This means that any key of a
map that resolves to a scalar value can be used in any position where you could
use a variable of the same type of that value. So, if you have something like
this:

```ldpl
store <number-var or number> in <number-var>
```

You could use a `number map` with a particular key where it says number-var,
just like in the `store - in` examples in the code extracts above
\(for example `myMap:"hello"`\).

As you'll see in the **Default Variable Values** section, you can access
undeclared keys of a map, just like if they were declared.
See the following example:

```ldpl
data:
  myMap is number map
procedure:
  display myMap:99
```

In the example above, `0` will be printed and no errors displayed during
compilation, even though the key `99` of `myMap` hasn't been explicitly
declared. This is because when you try to access an element that hasn't
been declared yet, LDPL declares it for you and initializes it to its type
default value.

It's important to note that this very feature is a double-edged weapon. While
you can use it to access uninitialized map keys, you cannot check if a value
exists in a map without initializing it if it wasn't there before. Statements
like **store key count of** and **store keys of** are provided as means to
overcome this situation.

In the **map statements** section, you'll find a collection of statements that
can be used to work with maps.

!!!warning
    In older versions of LDPL, **map**s were called **vector**s.
    Starting from LDPL 3.1.0 Diligent Dreadnoughtus, they have been renamed
    to reflect the real data structure they represent. While it might still be
    possible to call them vectors in code, and legacy code that declares maps
    as vectors is and will continue to be supported, this nomenclature is
    **deprecated** and shouldn't be used anymore.

## Multicontainers

As stated before, _"The name of a data type is composed of either a scalar
data type name (**number** or **text**) or a container type plus one or more
scalar or container type names."_ This means that you can declare variables like:

    :::ldpl
    myVariable is list of lists of text
    myOtherVariable is map of lists of maps of maps of lists of maps of numbers
    pleaseStop is list of maps of maps of lists of maps of maps of maps of lists of lists of maps of lists of lists of text

These variables are called **multicontainers**. Multicontainers hold other
containers, which can hold more containers or scalar values to an arbitrary
depth. For example, a `map of lists of text` is a **map** that holds **lists**
of **text** values. You may access a value stored in a `map of lists of text`
like so:

    :::ldpl
    display foo:"hi":0

where `hi` is the key used to access a list stored in the map, and `0` the
index used to access a text value stored in the list that was stored in the
map.

If you want to push a list to a `list of lists` or a map to a `list of maps` you
must use the `push list to _` and `push map to _` statements, respectively:

    :::ldpl
    data:
        listOfMaps is list of maps of texts
        listOfLists is list of lists of texts
    procedure:
        push map to listOfMaps
        store "Hello!" in listOfMaps:0:"hi!"
        # Pushes a map to listOfMaps and then stores
        # the value "Hello!" in the key "hi!" of the pushed map
        push list to listOfLists
        push "Hello!" listOfLists:0
        # Pushes a map to listOfLists and then pushes
        # the value "Hello!" at index 0 of the pushed list

These will be explained in more detail in their respective sections.

The LDPL compiler supports plural data-type names, as shown above. One can
use `numbers` instead of `number`, `texts` instead of `text`,
`lists` instead of `lists` and `maps`
instead of `map`. A `list of list of number` is the same as a `list of lists of numbers`.

!!!Note
    In LDPL 4.3, multicontainers were introduced with a right-to-left syntax.
    A `map of list of text` was defined as `text list map`. This syntax is
    still supported.

## Default Type Values

In LDPL, each variable is initialized with a value by default. This means
that when you declare a variable, it will, by default, hold this value
until it's changed.

 * **Number** variables are initialized with the value `0`. Each element of
 a **number map** is a number variable, and thus also initialized to `0`.
 * **Text** variables are initialized to the empty string `""`. The same goes
 for **text maps**, where each element it contains is also initialized to `""`.
 * **Lists** are initialized empty by default and trying to access a
 non-existing index will result in an error.
 * Keys of **Maps of Lists** (`map of list`) are declared as empty lists of the
 scalar type of the multicontainer by default.

## Predeclared Variables

Some variables in LDPL are already declared for you without you having to
declare them. These variables are the **argv** text list, and the **errorcode**
and **errortext** variables.

### The *argv* list variable

Every LDPL program comes with the `argv` **text list** variable declared by
default.

If you pass command line arguments to your LDPL compiled program \(running, for
example, something like `myBinary argument1 argument2)`, the values stored
in the `argv` list \(_argument vector_\) will be the values of each argument
passed \(in this case, `"argument1"` will be stored in `argv:0` and
`"argument2"` in `argv:1`\).

!!!hint
    Given that `argv` is a **text list**, the values passed as arguments are
    always stored as **text**, even numbers.

Naturally, if no arguments are passed to the program, the `argv` list will be
empty.

### The *errorcode* and *errortext* variables

Some LDPL operations may fail when executed. Maybe you tried loading a file
that wasn't there or getting the ASCII value of a multi-byte emoji. These
operations make use of the `errorcode` and `errortext` variables to
tell you if they ran successfully or not.

The `errorcode` and `errortext` variables come declared by default.
Some statements may modify their values to express their results.

The `errorcode` variable is a **number** variable. It will hold the value 0
if the statement ran successfully, and any other number if it did not.

The `errortext` variable is a **text** variable that will be empty if the
statement ran successfully. If it did not, it will store a human readable
description of what went wrong.

The `errorcode` and `errortext` variables can be read and written like any other
LDPL variable.

!!!warning
    When handling error checks, please bear in mind that the content of the
    `errortext` variable may change in future releases of LDPL. The value
    stored in `errorcode`, however, will not change and so that's the value
    that should be used to check whether an operation ran successfully or not.

---

# Constants

Constants are immutable `NUMBER` or `TEXT` values declared in the `DATA`
section. Their value must be a literal known at compile time.

```ldpl
DATA:
MAXIMUM-RETRIES IS CONSTANT NUMBER WITH VALUE 5
APPLICATION-NAME IS CONSTANT TEXT WITH VALUE "Example"

PROCEDURE
DISPLAY APPLICATION-NAME " retries " MAXIMUM-RETRIES LF
```

A constant can be used anywhere a number or text expression is accepted,
including conditions, collection indexes, arithmetic, display statements, and
procedure calls. It cannot be used as the destination of `STORE`, `ACCEPT`, an
arithmetic statement, or a loop iteration variable. Attempts to modify it are
compile-time errors.

LDPL passes sub-procedure parameters by reference. When a constant is passed as
a parameter, the compiler passes a mutable temporary copy, using the same rule
as literal parameters. Changes made by the sub-procedure therefore do not
change the constant.

---

# Structures

Structures group related values of different types into one statically typed
value. Structure declarations appear before the `DATA` and `PROCEDURE`
sections.

```ldpl
STRUCTURE Address
    city IS TEXT
    postal-code IS NUMBER
END STRUCTURE

STRUCTURE Person
    name IS TEXT
    age IS NUMBER
    address IS Address
    aliases IS LIST OF TEXT
END STRUCTURE
```

A structure field may be `NUMBER`, `TEXT`, a `LIST`, a `MAP`, or a structure
that was declared earlier in the source. Structures cannot contain themselves
directly or through a collection. This keeps every value finite and gives
structure copies straightforward value semantics.

## Declaring and accessing values

Use a structure name anywhere a data type is accepted:

```ldpl
DATA:
alice IS Person
people IS LIST OF Person
directory IS MAP OF Person
```

The `:` operator is type-directed. On a structure it selects a field; on a list
or map it selects an element. These accesses can be mixed freely:

```ldpl
STORE "Alice" IN alice:name
STORE "Córdoba" IN alice:address:city
DISPLAY people:0:address:city
DISPLAY directory:"alice":name
```

Field names are checked at compile time. Selecting an unknown field or using a
field with an incompatible statement produces an LDPL compiler error.

## Copying and comparing

`COPY` copies a complete structure by value. The source and destination must
have exactly the same structure type. Nested structures and containers are
copied as well, so later changes to the source do not change the copy.

```ldpl
COPY alice TO another-person
COPY alice TO directory:"alice"
```

Structures of the same type support equality and inequality conditions:

```ldpl
IF alice = another-person THEN
    DISPLAY "The values are equal." LF
END IF
```

Ordering comparisons such as `<` and `>` are not defined for structures.

## Lists, maps, and procedures

Push an existing structure value into a list with the regular `PUSH` statement.
Assign a structure to a map element with `COPY`:

```ldpl
PUSH alice TO people
COPY alice TO directory:"alice"
```

Structures can be procedure parameters and local variables. Like all LDPL
parameters, structure parameters are passed by reference:

```ldpl
SUB-PROCEDURE HAVE-BIRTHDAY
PARAMETERS:
person IS Person
LOCAL DATA:
new-age IS NUMBER
PROCEDURE
IN new-age SOLVE person:age + 1
STORE new-age IN person:age
END SUB-PROCEDURE
```

## C++ extensions

Generated structure types are available to included C++ extensions. The stable
C++ type name is `ldpl_structure_` followed by the encoded uppercase LDPL name.
Fields use the regular generated variable prefix, `VAR_`.

For this LDPL declaration:

```ldpl
STRUCTURE Person
    name IS TEXT
    age IS NUMBER
END STRUCTURE

DATA:
shared IS EXTERNAL Person
```

the extension can define and modify the value as follows:

```cpp
ldpl_structure_PERSON SHARED;

void POPULATE()
{
    SHARED.VAR_NAME = "Alice";
    SHARED.VAR_AGE = 42;
}
```

For structure and field names made exclusively from ASCII letters and digits,
this mapping is direct. Other bytes—including underscores and punctuation—are
encoded as `c`, their unsigned decimal byte value, and `_`, following LDPL's
regular generated-identifier rules. External variable names continue to use
the separate external identifier rules described in the C++ extensions guide.

---

# Procedures

## The Procedure Section

The **procedure** section is where all the code of a LDPL program that is not a
variable declaration is written. An LDPL program **must** contain a procedure
section, even if it's empty. Execution should and will fail otherwise.

Within the procedure section, every line can contain either a comment,
a statement, a statement and a comment or be empty. No two statements can be
written on the same line.

An example procedure section may end up looking like this:

    :::ldpl
    procedure:
        store 5 in foo
        store "hi there" in bar:"hi"
        # Note that these are the variables
        # declared in the data section above.

Code within the procedure section is executed from top to bottom,
skipping sub-procedure declarations, unless they are explicitly called.

Available statements and sub-procedure declarations will be explained further
in the following sections of this document.

## Sub-procedures
A **sub-procedure** is a piece of code that can be called and executed from other
parts of the script. Sub-procedure subsections must be declared within the
**procedure** section of the code using a `sub-procedure <name>` statement and
end with an `end sub-procedure` statement. Alternatively, the shorter versions
`sub <name>` and `end sub` may be used. Bear in mind that you can't define a
sub-procedure within a sub-procedure.

Sub-procedures may be invoked at any point in your code by **calling** them with
the `call` statement. When you do that, the sub-procedure is executed and once
it finishes executing, the line after the `call` that called the sub-procedure
is executed and execution continues normally. More on the call statement later.

Also bear in mind that you can `call` a
sub-procedure before it has been declared, but the compilation process will
fail if the compiler doesn't find the sub-procedure once it has parsed all the
files in your program.

The full syntax for declaring sub-procedures is this one:

    :::ldpl
    sub-procedure procedureName
        parameters:
            # parameters go here
        local data:
            # local variable declarations go here
        procedure:
            # code goes here
    end sub-procedure

Or you may, as stated, use the shorter version:

    :::ldpl
    sub procedureName
        parameters:
            # parameters go here
        local data:
            # local variable declarations go here
        procedure:
            # code goes here
    end sub

In context, the full declaration of a sub-procedure looks like this:

    :::ldpl
    data:
        # ...
    procedure:
        # ...
        sub mySubprocedure
            parameters:
                # ...
            local data:
                # ...
            procedure:
                # ...
        end sub

The **parameters** and local **data** sub-sections are optional (more on these
later). If you decide to not include any of those sub-sections, you can skip
the **procedure** tag altogether and just go ahead writing your code like this:

    :::ldpl
    sub someOtherSub
        display "Hello there!" lf
    end sub

You cannot have more than one sub-procedure with the same name. Also,
sub-procedure names must follow the guidelines stated in the **Naming Schemes**
section of this document.

### The Procedure Subsection:

In the **procedure** sub-section of the sub-procedure you may write the code
of your sub-procedure using statements like in the main **procedure** section.
In this procedure sub-section, however, you may also use the `RETURN` statement
to halt execution of the sub-procedure and return to the point where it was
called from.

### The Parameters and Local Data Sub-Sections

Within the **parameters** and **data** sub-sections of a function you may only
declare variables just like in the global **data** section. The variables
defined here, however, can only be used inside the procedure sub-section of the
same sub-procedure they where declared in.

Variables between the parameters and local data sub-sections may not share
names.

If a variable declared within the parameters or data sub-sections of
a sub-procedure shares its name with a global variable, when using that name
within the procedure section of the sub-procedure, it will always refer to the
variable declared in said sub-procedure and not the global one.

At the start of the sub-procedure execution, all the variables declared in its
**local data** section will be initialized with their type default values, and
each invocation of the function will have its own copy of the local variables.
This is important if you want to implement recursive sub-procedures:

    :::ldpl
    data:
        execution is number
    procedure:
        sub myRecursiveSub
            local data:
                myLocalVar is number
            procedure:
                in executions solve executions + 1
                if executions is equal to 3 then
                    return # We don't want this to run forever!
                end if
                display "[myLocalVar starts at " myLocalVar "!"
                store executions in myLocalVar
                call myRecursiveSub
                display "I'm execution n°" myLocalVar "!]"
        end sub

        call myRecursiveSub

That weird recursive function displays the following output:

    :::text
    [myLocalVar starts at 0![myLocalVar starts at 0!I'm execution Nº2!]I'm execution Nº1!]

!!!hint
    Most of the statements used in this example will be explained later.
    Don't feel bad if you don't yet understand completely what that sub-procedure
    does.

Variables declared within the **parameters** sub-section are quite different.
When calling sub-procedures using the `call` statement, you may also use the
optional `with` keyword to specify values to be passed to the sub-procedure.
The variables declared in the **parameters** sub-section will take these values,
following the order they were declared in.

For example, if you declare a sub-procedure like this:

    :::ldpl
    sub addTwoNumbers
        parameters:
            a is number
            b is number
            c is number
        procedure:
            # ...
    end sub

You may then call it like this:

    :::ldpl
    call addTwoNumbers with 5, 6, 7

And `a` will take the value 5, `b` the value 6 and `c` the value 7.

While this is fine, it gets more powerful when using variables instead of
fixed values. LDPL is a pass-by-reference language. This means that if you
pass a variable to a sub-procedure with the `with` keyword and its value is
assigned to a parameter variable, if you modify that parameter variable the
original variable will be modified as well. Let's see an example:

    :::ldpl
    data:
        result is number

    procedure:
        sub addTwoNumbers
            parameters:
                a is number
                b is number
                c is number
            procedure:
                in c solve a + b
        end sub

        # the variable result is initialized to 0 by default
        call addTwoNumbers with 4, 5, result
        display "The result is: " result "." lf

!!!hint
    The `in _ solve _` statement is used to solve mathematical expressions.
    If you execute, for example, `in foo solve 5 + 6 - 8`, the result of solving
    5 + 6 - 8 will be stored in the number variable `foo`.


That code displays the following text:

    :::text
    The result is 9.

This is because, as we called the variable with a variable as a parameter
(`call addTwoNumbers with 4, 5, result`, **result** is the variable here) it was
*somewhat* aliased to the local parameter variable `c` and, thus, when we
solved `a + b` in `c`, we stored the result of `a + b` in `result`.

Passing variables by reference lets you return results from your sub-procedure,
as shown in the example above.

---

# Expressions and returning sub-procedures

LDPL expressions combine literals, variables, constants, structure or
collection accesses, operators, and calls to returning sub-procedures. Use
`SET` to assign the result of an expression:

```ldpl
SET subtotal TO price * quantity
SET total TO subtotal + tax - discount
SET label TO "Hello, " + name
```

NUMBER expressions support unary `-`, `+`, `-`, `*`, `/`, `%`, and `MODULO`.
TEXT values support `+` when both operands are TEXT. LDPL does not implicitly
mix NUMBER and TEXT operands. Parentheses control grouping. Multiplication,
division, and modulo bind more tightly than addition and subtraction.
Because hyphens are valid in LDPL names, binary subtraction must have spaces
around `-`; `price - discount` subtracts, while `price-discount` is one name.

Comparisons use `=`, `<>`, `<`, `>`, `<=`, and `>=`. Conditions compose with
`NOT`, `AND`, and `OR`, in that precedence order. They can be used in `IF`,
`ELSE IF`, and `WHILE`:

```ldpl
IF price * quantity >= 100 AND NOT SOLD-OUT(item) = 1 THEN
    DISPLAY "bulk order", LF
END IF
```

The existing English comparison forms, such as `IS GREATER THAN`, remain
available.

## Returning sub-procedures

Add `RETURNS <type>` to a sub-procedure and return a value with `RETURN`:

```ldpl
SUB-PROCEDURE CALCULATE-TOTAL RETURNS NUMBER
PARAMETERS:
price IS NUMBER
quantity IS NUMBER
PROCEDURE
RETURN price * quantity
END SUB-PROCEDURE
```

Call it by writing its name followed by parentheses. Commas between arguments
are mandatory:

```ldpl
SET total TO CALCULATE-TOTAL(price, quantity)
SET result TO MAXIMUM(10, DOUBLE(value) + 5)
```

`CALCULATE-TOTAL(price quantity)` is invalid. Empty calls use `NAME()`.
Returning sub-procedures can be called before their definitions and can call
one another recursively.

A returning sub-procedure may return NUMBER, TEXT, a structure, or any LIST or
MAP type. Its arguments are passed by value, so changing a parameter inside it
does not modify the caller. Ordinary non-returning sub-procedures retain their
existing reference parameter behavior.

Mark a returning parameter with `REFERENCE` when mutation is intentional. The
caller must then supply a mutable variable or field, not a literal, constant,
or computed expression:

```ldpl
SUB-PROCEDURE INCREMENT RETURNS NUMBER
PARAMETERS:
value IS REFERENCE NUMBER
PROCEDURE
IN value SOLVE value + 1
RETURN value
END SUB-PROCEDURE
```

At least one value-bearing `RETURN` is required. If execution follows a path
that reaches the end without returning, LDPL raises a safe runtime error that a
surrounding `TRY` can handle.

```ldpl
SUB-PROCEDURE MAKE-PERSON RETURNS Person
PARAMETERS:
name IS TEXT
age IS NUMBER
LOCAL DATA:
result IS Person
PROCEDURE
STORE name IN result:name
STORE age IN result:age
RETURN result
END SUB-PROCEDURE
```

Returning calls are expressions and may be nested, used as arguments, or
combined with operators. Structure fields and collection elements can be read
directly from returned values, for example `MAKE-PERSON("Ada", 30):name` or
`LOAD-PEOPLE():0:name`. Module calls use the same syntax:

```ldpl
SET distance TO MATH:DISTANCE(point-a, point-b)
DISPLAY TEXT:UPPERCASE(name), LF
```

## Commas in regular calls

Arguments to ordinary `CALL` statements are also comma-separated:

```ldpl
CALL UPDATE-TOTAL WITH price, quantity, total
CALL LOG WITH FORMAT-MESSAGE(name, total)
```

Spaces alone do not separate arguments. A single argument needs no comma.
Expression arguments passed to an ordinary reference procedure are placed in a
temporary value; mutable variables continue to be passed by reference.

## Output expressions

`DISPLAY` and `PRINT` accept comma-separated expressions when an expression is
used. Commas separate output values and commas inside calls separate call
arguments:

```ldpl
DISPLAY "Total: ", CALCULATE-TOTAL(price, quantity), LF
DISPLAY "Full name: " + FULL-NAME(person), LF
```

The older space-separated form remains valid for simple output values.

---

# Control Flow Statements

!!!Note
    While this section is up-to-date and complete, it has to be reformated
    to be easier on the eyes. All UPPERCASE statement names and code should
    be changed to lowercase.

## `STORE _ IN _`

The `STORE` statement assigns a value to a variable.

**Syntax:**

	:::ldpl
	STORE <NUMBER-VAR or NUMBER or TEXT-VAR or TEXT> IN <NUMBER-VAR or TEXT-VAR>


**Type Conversion Notes:**

If the value to be stored is NUMBER and it's to be stored in a TEXT variable,
the value will be converted to text, so `15` will be turned into `"15"`. If the
value to be stored is a TEXT value two things can happen. If it contains any
non-numeric characters \(for example letters, or more than one minus sign or
more than one decimal point, for example `"--1.2"` or `"15a"`\) the conversion
will fail and 0 will be stored in the NUMBER variable. If the TEXT contains a
proper number, though, for example `"-416.419"` or `"89"` it will be converted
to its number equivalent and stored in the variable. If a string literal depicting
a number is preceded by leading zeros, these will be trimmed \(turning `0005`
into `5`, `-0002.3` into `-2.3` and `00.23` into `0.23`\).

## `IF _ IS _ THEN`

The `IF` statement evaluates if the condition given is positive. If it is, the code in the positive branch is executed. If it is not, the code in the negative branch is executed \(if available\). Execution then continues normally.

**Syntax:**

```ldpl
IF <CONDITION> THEN
	#Code goes here (positive branch)
ELSE
	#Code goes here (negative branch)
END IF
```

or

```ldpl
IF <CONDITION> THEN
	#Code goes here (positive branch)
END IF
```

The `<CONDITION>` may be a relational operator between two values with the same type:

* `<NUMBER-VAR or NUMBER> IS <REL-OP-A> <NUMBER-VAR or NUMBER>`
* `<TEXT-VAR or TEXT> IS <REL-OP-A> <TEXT-VAR or TEXT>`
* `<NUMBER LIST> IS <REL-OP-B> <NUMBER LIST>`
* `<TEXT LIST> IS <REL-OP-B> <TEXT LIST>`
* `<NUMBER MAP> IS <REL-OP-B> <NUMBER MAP>`
* `<TEXT MAP> IS <REL-OP-B> <TEXT MAP>`

**Possible values of `REL-OP-A`:**

* `EQUAL TO`
* `NOT EQUAL TO`
* `GREATER THAN`
* `LESS THAN`
* `GREATER THAN OR EQUAL TO`
* `LESS THAN OR EQUAL TO`

**Possible values of `REL-OP-B`:**

* `EQUAL TO`
* `NOT EQUAL TO`

For containers, both values must have the same type. You **cannot** compare, for example,
a `list of lists of numbers` with a `list of lists of lists of numbers` or a `number map`
with a `text map`.

The `<CONDITION>` may also be a membership operator:

* `<NUMBER-VAR or NUMBER or TEXT-VAR or TEXT> IN <LIST>`
* `<NUMBER-VAR or NUMBER or TEXT-VAR or TEXT> IN <MAP>`

When using a membership operator, if the second value is a list, it checks if the first value
is contained within that list. If the second value is a map, however, it checks if the first
value is contained within the keys of that map.

The first value must always be a scalar value, you **cannot** check if, for example, a
`map of numbers` is contained within a `list of maps of numbers`.

You can also write **compound conditions** using `AND`, `OR` and parenthesis:

* `<CONDITION> AND <CONDITION>` is positive if both conditions are positive
* `<CONDITION> OR <CONDITION>` is positive if any of the conditions is positive
* `( <CONDITION> )` is positive if the condition is positive and it's used to alter the default precedence

The `AND` has higher precedence than `OR`, and the conditions inside parenthesis will be evaluated first. That means that `C1 AND C2 OR C3` is the same as `( C1 AND C2 ) OR C3`, but you can make the `OR` evaluate first if you write `C1 AND ( C2 OR C3 )`. Mind the spaces surrounding the parenthesis: `(<CONDITION>)` is **not** a
valid condition, while `( <CONDITION> )` is.

Both `AND` and `OR` perform short-circuit evaluation: If the first operand of an AND is negative the second will not be evaluated and the `AND` condition is determined as negative. If the first operand of an OR is positive the second will not be evaluated and the `OR` condition is determined as positive.

For example:

```ldpl
DATA:
	names IS TEXT LIST
	length IS NUMBER
PROCEDURE:
	GET LENGTH OF names IN length
	IF length IS GREATER THAN 0 AND ( names:0 IS EQUAL TO "Alice" OR names:0 IS EQUAL TO "Bob" ) THEN
		#Code
	END IF
```

The `names` list is empty, so the `length is greater than 0` condition is negative, and the second one is not evaluated \(and the execution continues after the `END IF`\). Thanks to short-circuit evaluation `names:0` is not evaluated and we don\`t get an index out of range runtime error!

## `ELSE IF _ IS _ THEN`

The `ELSE IF` statement is equivalent to writing an `IF` statement inside the `ELSE` statement of another `IF` statement, but shorter. Must be used after an IF statement and before `END IF` or `ELSE`.

**Syntax:**

All the different `IF` variants of the [IF statement](#control-flow-statements) apply, just with `ELSE` added before them.

**Example:**

```ldpl
DATA:
	name IS TEXT
PROCEDURE:
	STORE "Mike" IN name
	IF name IS equal to "John" THEN
		DISPLAY "Hello there, John!" CRLF
	ELSE IF name IS equal to "Mike" THEN
		DISPLAY "Hello there, Mike!" CRLF
	ELSE IF name IS equal to "Robert" THEN
		DISPLAY "Hello there, Robert!" CRLF
	ELSE
		DISPLAY "I don't know you, " name CRLF
	END IF
```



## `WHILE _ IS _ DO`

The `WHILE` statement evaluates if the condition given is positive. While it is, the code between the `WHILE` and `REPEAT` statements is repeatedly ran.

**Syntax:**

```ldpl
WHILE <CONDITION> DO
	#Code goes here
REPEAT
```

The `<CONDITION>` that you can use are the same as the [IF](#control-flow-statements) statement ones.

## `FOR _ FROM _ TO _ STEP _ DO`

Use `FOR` when you want to do something once for each number in a range.
The loop starts at `FROM` and stops before the number after `TO`.
Use `STEP 2` to count by twos or a negative step, like `STEP -1`,
to count down.

Save this example as `count.ldpl`. Compile it with `ldpl count.ldpl`,
then run `./count-bin`.

```ldpl
DATA:
    count IS NUMBER

PROCEDURE
    FOR count FROM 0 TO 10 STEP 2 DO
        PRINT count
    REPEAT
```

You'll see one number per line.

```text
0
2
4
6
8
```

To print `10` too, add `INCLUSIVE` after it.

```ldpl
FOR count FROM 0 TO 10 INCLUSIVE STEP 2 DO
    PRINT count
REPEAT
```

You can leave out `STEP` to count by ones. Use an explicit negative step
when counting down with `INCLUSIVE`.

## `FOR EACH _ IN _ DO`

The `FOR EACH` statement repeatedly run the code in its body for every element in a given `LIST` or `MAP`. At the start of each iteration an element of the collection is assigned to a variable matching its type. This even works with multicontainers. For example, you can iterate a `NUMBER MAP LIST` using a `NUMBER MAP` as the iteration variable.

If the collection is a `LIST`, its elements will be iterated increasingly from index `0`, while in the case of a `MAP` all the elements will be iterated in no particular order.

!!! info
    Starting from LDPL 5 *Groovy Gualicho*, `FOR EACH` iterates over the may keys, instead of its elements. The iteration variable type must thus be `TEXT`.

**Syntax:**

```ldpl
FOR EACH <VAR> IN <LIST or MAP> DO
	#Code goes here
REPEAT
```

**Example:**

```ldpl
DATA:
	letter IS TEXT
	letters IS TEXT LIST
PROCEDURE:
	PUSH "L" TO letters
	PUSH "D" TO letters
	PUSH "P" TO letters
	PUSH "L" TO letters
	FOR EACH letter IN letters DO
		DISPLAY letter
	REPEAT
	# Will display "LDPL"
```

## `BREAK`

The `BREAK` statement breaks the execution of the innermost `WHILE`, `FOR` or `FOR EACH` loop. Will throw a compiler error if used outside one.

**Syntax:**

```ldpl
BREAK
```

## `CONTINUE`

The `CONTINUE` statement jumps to the next iteration of the innermost `WHILE` or `FOR` loop. Will throw a compiler error if used outside one.

**Syntax:**

```ldpl
CONTINUE
```

## `CALL SUB-PROCEDURE`

The `CALL SUB-PROCEDURE` statement executes a SUB-PROCEDURE. Once the SUB-PROCEDURE returns, execution continues from the line following the `CALL SUB-PROCEDURE`.

**Syntax:**

```ldpl
CALL SUB-PROCEDURE <sub-procedure name>
CALL SUB-PROCEDURE <sub-procedure name> WITH <argument>, <argument>, ...
```

Or

```ldpl
CALL <sub-procedure name>
CALL <sub-procedure name> WITH <argument>, <argument>, ...
```

Of course, a SUB-PROCEDURE must be declared **somewhere** in your program for you to call it.

If the SUB-PROCEDURE you call doesn't have any declared parameters, you must call it without the `WITH` keyword. Otherwise, include `WITH` and pass all required parameters in declaration order. Commas between arguments are mandatory. A single argument does not need a comma.

## `RETURN`

The `RETURN` statement exits a non-returning SUB-PROCEDURE. In a SUB-PROCEDURE declared with `RETURNS <type>`, use `RETURN <expression>` to return its value.

**Syntax:**

```ldpl
RETURN
RETURN <expression>
```

## `EXIT`

The `EXIT` statement ends execution of the program.

**Syntax:**

```ldpl
EXIT
```

## `GOTO and LABEL`

> "If you want to go somewhere, goto is the best way to get there."
> -- Ken Thompson

The `GOTO` statement performs a **one-way transfer** of control to a line of code marked by a `LABEL` statement. In lame man terms, the execution jumps to the line where the wanted `LABEL` is found and continues from there.

While maligned by [Edsger W. Dijkstra](https://en.wikipedia.org/wiki/Edsger_W._Dijkstra) and his cohorts, `GOTO` is very useful in many situations. Its reputation is undeserved and mostly perpetuated by people that don't understand the origins of the criticism or how the statement can be used.

You also can't make a COBOL-_esque_ language without `GOTO`, so \(due to popular request\) we've added it to the language.

**Syntax:**

```text
LABEL <labelName>
```

```text
GOTO <labelName>
```

!!!hint
	Label names follow the naming rules stated in the **Identifier Naming Schemes** section of this documentation.


**Example:**

```ldpl
PROCEDURE:
	GOTO start

	LABEL start
	display "> starting..." crlf

	GOTO ending

	LABEL middle
	display "> entering the middle section..." crlf

	sub cool-code
		GOTO cool
		display "hmm... is this cool?" crlf
		LABEL cool
		display "wow, yeah! cool code!" crlf
	end sub

	LABEL ending
	CALL cool-code
	display "> that's the end" crlf
```

In the output of this program you can see the `middle` LABEL and the start of the `cool-code` SUB-PROCEDURE are skipped:

```text
> starting...
wow, yeah! cool code!
> that's the end
```

In order to keep `GOTO` from turning your source into _unmaintainable spaghetti code_, both your `GOTO` statements and the `LABEL`s they jump to have to be declared together in the same sub-procedure or in the main code body of an LDPL program. You can't `goto` across sub-procedures or into them, or anything like that.

## `CREATE STATEMENT _ EXECUTING _`

The `CREATE STATEMENT` statement lets you add custom statements to LDPL that execute SUB-PROCEDUREs.

**Syntax:**

```ldpl
CREATE STATEMENT <TEXT> EXECUTING <sub-procedure name>
```

The `TEXT` describes the new statement syntax and must contain tokens separated by whitespace. Each token can be a keyword, which is a word with `A-Z` characters \(preferably in English\), or `"$"`, a character that marks where parameters are passed. At least one keyword token is required and the number of `"$"` tokens must be the same as the number of parameters of the SUB-PROCEDURE you pass after `EXECUTING`. For example, a valid `TEXT` is `"DISPLAY $ $ TIMES"` if the SUB-PROCEDURE has exactly two parameters. The SUB-PROCEDURE must be declared before creating the statement.

After a statement is created you can use it like any other LDPL statement in `PROCEDURE` sections, just write a line with all the tokens of the `TEXT` in the same order but placing values instead of `"$"`. The types of the values must be the same as the parameter types of the SUB-PROCEDURE the statement executes following the same order. Using the new statement will produce the same effect as `CALL`ing the SUB-PROCEDURE \(parameters are passed by reference too\).

You can create two different statements with same `TEXT` and use both if at least one of the parameter types are different in each SUB-PROCEDURE, because the resulting syntaxes will differ from each other. Using this you can create two versions of the same statements dealing with different parameter types, like the first example shows.

Bear in mind that a line in your program could match more than one statement: If all of them were created with `CREATE STATEMENT`, the one that was created first will be executed. If one of the them is a LDPL built-in statement, this will be executed. For example, if you create `"DISPLAY $ $ TIMES"`, declare a variable `TIMES` and use the line `DISPLAY "Hi!" 3 TIMES`, the LDPL `DISPLAY` statement will be executed, because the line matches its syntax. This is illustrated in the second example.

**Example 1:**

```ldpl
PROCEDURE:
	SUB-PROCEDURE displayNValueTimes
	PARAMETERS:
		value is number
		times is number
	LOCAL DATA:
		i is number
	PROCEDURE:
		FOR i FROM 0 TO times STEP 1 DO
		DISPLAY value " "
		REPEAT
	END SUB-PROCEDURE
	CREATE STATEMENT "DISPLAY $ $ TIMES" EXECUTING displayNValueTimes
	# Syntax for this new statement: DISPLAY <NUMBER or NUMBER-VAR> <NUMBER or NUMBER-VAR> TIMES

	SUB-PROCEDURE displayTValueTimes
	PARAMETERS:
		value is text
		times is number
	LOCAL DATA:
		i is number
	PROCEDURE:
		FOR i FROM 0 to times STEP 1 DO
		DISPLAY value " "
		REPEAT
	END SUB-PROCEDURE
	CREATE STATEMENT "DISPLAY $ $ TIMES" EXECUTING displayTValueTimes
	# Syntax for this new statement: DISPLAY <TEXT or TEXT-VAR> <NUMBER or NUMBER-VAR> TIMES

	# We can imagine that we have only one new statement:
	# DISPLAY <NUMBER or NUMBER-VAR or TEXT or TEXT-VAR> <NUMBER or NUMBER-VAR> TIMES

	DISPLAY 100 2 TIMES # This executes: CALL displayNValueTimes with 100, 2
	DISPLAY "Hi!" 3 TIMES # This executes: CALL displayTValueTimes with "Hi!", 3

	# This program displays "100 100 Hi! Hi! "
```

**Example 2:**

```ldpl
DATA:
	times is number
PROCEDURE:
	SUB-PROCEDURE displayTValueTimes
	PARAMETERS:
		value is text
		times is number
	LOCAL DATA:
		i is number
	PROCEDURE:
		FOR i FROM 0 to times STEP 1 DO
			DISPLAY value " "
		REPEAT
	END SUB-PROCEDURE
	CREATE STATEMENT "DISPLAY $ $ TIMES" EXECUTING displayTValueTimes
	# Syntax for this new statement: DISPLAY <TEXT or TEXT-VAR> <NUMBER or NUMBER-VAR> TIMES

	DISPLAY "Hi!" 3 TIMES # This executes the LDPL DISPLAY statement!
	# This program displays "Hi!30" because times is equal to 0
```

## `CALL EXTERNAL _`

!!!hint
    This section talks about external sub-procedure calling for **C++ Extensions**. If
    you have not read the section on C++ Extensions yet, ignore this and then come
    back later.


The `CALL EXTERNAL` statement executes a SUB-PROCEDURE defined in an extension to LDPL, typically in C++. It otherwise operates the same as `CALL SUB-PROCEDURE`, except that external SUB-PROCEDURES do not receive parameters.

**Syntax:**

```text
CALL EXTERNAL <external sub-procedure name>
```

**Example:**

```text
CALL EXTERNAL http-get
```

---

# Modules

Modules give included LDPL source files an explicit namespace. Import a file
before the importing program's `DATA` and `PROCEDURE` sections:

```ldpl
IMPORT HTTP FROM "http.ldpl"
```

The equivalent file-first form is:

```ldpl
IMPORT "http.ldpl" AS HTTP
```

The imported file is an ordinary LDPL source file with its own optional
structures and `DATA` section and its own required `PROCEDURE` section. Its
module-level executable statements run as initialization code before the
importing file's procedure statements.

Every module-level declaration is qualified by the import name:

```ldpl
CALL HTTP:GET WITH url, response
DISPLAY HTTP:DEFAULT-TIMEOUT LF

DATA:
reply IS HTTP:Response
```

Returning module procedures are expression calls:

```ldpl
SET reply TO HTTP:GET(url)
```

Inside `http.ldpl`, these names are written without the `HTTP:` prefix. This
lets the module refer naturally to its own globals, constants, structures, and
sub-procedures while preventing collisions with the importing program.

The `:` remains type-directed. The first colon in `HTTP:response` selects an
export from a module; later colons select structure fields or collection
elements, so expressions such as `HTTP:last-response:headers:"content-type"`
work naturally.

Import names must be unique within a compilation. `INCLUDE` remains available
for intentional textual inclusion without a namespace.

---

# Input and output

## `DISPLAY`

The `DISPLAY` statement outputs the values passed to the output stream. `CRLF` means line break and is a sugar syntax for the `"\n"` escape sequence.

**Syntax:**

```ldpl
DISPLAY <multiple NUMBER, TEXT, TEXT-VAR, NUMBER-VAR or CRLF>
```

**Example:**

```ldpl
DISPLAY "Hello, " nameVariable "! This is a number -> " 89.1 " :)" CRLF
```

## `PRINT`

The `PRINT` statement outputs the values passed to the output stream and then prints a line break. It's
equivalent to using `DISPLAY` with a `CRLF` at the end.

**Syntax:**

```ldpl
PRINT <multiple NUMBER, TEXT, TEXT-VAR, NUMBER-VAR or CRLF>
```

**Example:**

```ldpl
PRINT "Hello, " nameVariable "! This is a number -> " 89.1 " :)"
```

## `ACCEPT _`

The `ACCEPT` command is used to gather input from the user. If a TEXT variable is specified, anything the user enters before pressing the 'return' key will be accepted. If a NUMBER variable is specified, the user must enter a number \(if any non-numeric key is entered, the error message "Redo from start" will be output and the ACCEPT command rerun\).

**Syntax:**

```ldpl
ACCEPT <TEXT-VAR or NUMBER-VAR>
```

## `EXECUTE _`

The `EXECUTE` statement executes the specified system command.

**Syntax:**

```ldpl
EXECUTE <TEXT or TEXT-VAR>
```

**Example 1:**

```ldpl
# Prepare the command to execute
IN myTextVar JOIN "echo " myVariable " >> myFile"
# Execute it
EXECUTE myTextVar
```

**Example 2:**

```ldpl
# Execute "dir" to list the files in the current directory under Windows
EXECUTE "dir"
```

## `EXECUTE _ AND STORE OUTPUT IN _`

The `EXECUTE - AND STORE OUTPUT IN` executes the specified command and stores any resulting text in the passed variable.

**Syntax:**

```ldpl
EXECUTE <TEXT or TEXT-VAR> AND STORE OUTPUT IN <TEXT-VAR>
```

## `EXECUTE _ AND STORE EXIT CODE IN _`

The `EXECUTE - AND STORE EXIT CODE IN` executes the specified command and stores the exit code in the passed variable.

**Syntax:**

```ldpl
EXECUTE <TEXT or TEXT-VAR> AND STORE EXIT CODE IN <NUM-VAR>
```

## `ACCEPT _ UNTIL EOF`

The `ACCEPT UNTIL EOF` statement accepts input from standard input until an EOF state is reached and stores all data gathered in TEXT-VAR.

**Syntax:**

```ldpl
ACCEPT <TEXT-VAR> UNTIL EOF
```

## `LOAD FILE _ IN _`


The `LOAD FILE` statement loads the contents of a file into a text variable.

**Syntax:**

```ldpl
LOAD FILE <TEXT or TEXT-VAR> IN <TEXT-VAR>
```

**Example:**

```ldpl
LOAD FILE "myFolder/myTextFile.txt" IN myVariable
```

**Error Codes:**

If the LOAD operation should fail, the following values will be returned into the `ERRORCODE` and `ERRORTEXT` variables:

* `ERRORCODE`: 1
* `ERRORTEXT`: "The file '&lt;filename&gt;' couldn't be opened."

!!!warning
	Always use the `ERRORCODE` variable to check if the operation was successful or not. Do **not** use `ERRORTEXT` for anything else than displaying the error found, as its contents may change in future releases of LDPL.

## `WRITE _ TO FILE _`

The `WRITE x TO FILE y` statement writes the value of `x` to the file called `y`. If the file already exists, everything in it will be overwritten by `x`.

**Syntax:**

```ldpl
WRITE <NUMBER or NUMBER-VAR or TEXT or TEXT-VAR> TO FILE <TEXT or TEXT-VAR>
```

**Example:**

```ldpl
WRITE "Hello there!" TO FILE "hello.txt"
```

**Error Codes:**

If the WRITE operation should fail, the `ERRORCODE` and `ERRORTEXT` variables will be set to the following values:

* `ERRORCODE`: 1
* `ERRORTEXT`: "Could not open '&lt;filename&gt;'"
* `ERRORCODE`: 2
* `ERRORTEXT`: "Could not write to '&lt;filename&gt;'"

## `APPEND _ TO FILE _`

The `APPEND x TO FILE y` statement appends the value of `x` to the file called `y`. If the file already exists, `x` will be added at the end of its contents.

**Syntax:**

```ldpl
APPEND <NUMBER or NUMBER-VAR or TEXT or TEXT-VAR> TO FILE <TEXT or TEXT-VAR>
```

**Example:**

```ldpl
APPEND "\nHow are you?" TO FILE "hello.txt"
```

in this case, the file `hello.txt` (created in the example of the `WRITE _ TO FILE _` function and modified as stated there) will contain the text

```text
Hello there!
How are you?
```

**Error Codes:**

If the APPEND operation should fail, the `ERRORCODE` and `ERRORTEXT` variables will be set to the following values:

* `ERRORCODE`: 1
* `ERRORTEXT`: "Could not open '&lt;filename&gt;'"
* `ERRORCODE`: 2
* `ERRORTEXT`: "Could not write to '&lt;filename&gt;'"

---

# Text operations

!!!Note
    While this section is up-to-date and complete, it has to be reformated
    to be easier on the eyes. All UPPERCASE statement names and code should
    be changed to lowercase.

## `IN _ JOIN _`

The `IN JOIN` statement concatenates two or more values and stores them in a TEXT variable. If any of those values is a number, it is converted to a string before concatenation.

**Syntax:**

```ldpl
IN <TEXT-VAR> JOIN <multiple NUMBER, TEXT, TEXT-VAR, NUMBER-VAR or CRLF>
```

**Example:**

```ldpl
IN myTextVariable JOIN "Hello World!" " " "Welcome to LDPL!" crlf
```

will store

```ldpl
"Hello World! Welcome to LDPL!\n"
```

in `myTextVariable`.


## `REPLACE _ WITH _ FROM _ IN _`


The `REPLACE` statement finds and replaces every occurrence of a value with another within a third value. The result is then stored in a TEXT variable.

**Syntax:**

```ldpl
REPLACE <NUMBER, NUMBER-VAR, TEXT-VAR or TEXT> FROM <NUMBER, NUMBER-VAR, TEXT-VAR or TEXT> WITH <NUMBER, NUMBER-VAR, TEXT-VAR or TEXT> IN <TEXT-VAR>
```

**Example:**

```ldpl
REPLACE "COBOL" FROM "COBOL is great!" WITH "LDPL" IN sentiment
DISPLAY sentiment crlf
```

Outputs:

```text
LDPL is great!
```

## `SPLIT _ BY _ IN _`


The `SPLIT` statement breaks up a single TEXT variable into multiple parts based on another TEXT variable and puts those parts into sub-indexes of a `TEXT LIST`, starting at the NUMBER `0` and incrementing by whole numbers. This allows you to break up a text sentence into multiple parts by splitting on spaces, for example. Or to split a file into lines by splitting on `"\n"`

To break TEXT into individual characters, split by the empty string of `""`.

**Syntax:**

```ldpl
SPLIT <TEXT-VAR or TEXT> BY <TEXT-VAR or TEXT> IN <TEXT-LIST>
```

**Example:**

```ldpl
DATA:
	parts IS TEXT LIST
PROCEDURE:
	SPLIT "Hello there!" BY " " IN parts
	display parts:0 crlf parts:1 crlf
```

will output:

```text
Hello
there!
```

**Split into characters:**

```ldpl
DATA:
	parts IS TEXT LIST
PROCEDURE:
	SPLIT "onomatopoeia" BY "" IN parts
	DISPLAY parts:3 " is M " crlf
```

will output:

```text
m is M
```

## `GET CHARACTER AT _ FROM _ IN _`

The `GET CHARACTER AT` statement gets the character at the position indicated by the NUMBER value from the TEXT value and stores it in a TEXT variable.

**Syntax:**

```ldpl
GET CHARACTER AT <NUMBER-VAR or NUMBER> FROM <TEXT-VAR or TEXT> IN <TEXT-VAR>
```

## `GET LENGTH OF _ IN _`

The `GET LENGTH OF` statement counts the number of characters in the passed TEXT and stores that number in the NUMBER variable.

**Syntax:**

```ldpl
GET LENGTH OF <TEXT-VAR or TEXT> IN <NUMBER-VAR>
```

## `GET BYTE COUNT OF _ IN _`

The `GET BYTE COUNT OF` statement counts the bytes in the passed TEXT and stores that number in the NUMBER variable.

**Syntax:**

```ldpl
GET BYTE COUNT OF <TEXT-VAR or TEXT> IN <NUMBER-VAR>
```

## `GET ASCII CHARACTER _ IN _`

The `GET ASCII CHARACTER` statement stores the character with the ASCII code passed in NUMBER or NUMBER-VAR in TEXT-VAR.

**Syntax:**

```ldpl
GET ASCII CHARACTER <NUMBER or NUMBER-VAR> IN <TEXT-VAR>
```

## `GET CHARACTER CODE OF _ IN _`

The `GET CHARACTER CODE OF` statement stores the ASCII code of the character passed in TEXT or TEXT-VAR in NUMBER-VAR. Will fail if the length of the string passed in TEXT or TEXT-VAR is not 1.

**Syntax:**

```c
GET CHARACTER CODE OF <TEXT or TEXT-VAR> IN <NUMBER-VAR>
```

**Error Codes:**

Multi-byte characters \(like emojis and non-ASCII characters\) cannot be parsed by this statement. When trying to do so, the operation will fail and the following values will be returned into the `ERRORCODE` and `ERRORTEXT` variables:

* `ERRORCODE`: 1
* `ERRORTEXT`: "Multibyte character received \(probably UTF-8\). Can't be parsed into a single number."

!!!warning
	Always use the `ERRORCODE` variable to check if the operation was successful or not. Do **not** use `ERRORTEXT` for anything else than displaying the error found, as its contents may change in future releases of LDPL.


## `STORE QUOTE _ IN _`

The `STORE QUOTE IN` statement allows you to store multiple lines in a single TEXT variable. Between the `STORE QUOTE IN` and `END QUOTE` statements whitespace is preserved literally, escape codes like `\t` and `\e` work the same as they do in regular text variables \(and can themselves be escaped using `\\`\), and double quotes \(`"`\) don't need to be escaped.

**Syntax:**

```python
STORE QUOTE IN <TEXT-VAR>
	#Text goes here
END QUOTE
```

**Example:**

```ldpl
DATA:
template IS TEXT

PROCEDURE:
STORE QUOTE IN template
<html>
	<head><title>{{title}}</title></head>
	<body>{{body}}</body>
</html>
END QUOTE

# ...code to use the template...
```

## `GET INDEX OF _ FROM _ IN _`


The `GET INDEX OF - FROM - IN` statement stores in a NUMBER variable the position of the first occurrence of a specified value in a string or TEXT variable. The first position of a string \(the first letter\) is considered to be the position number `0`. The value `-1` is stored if there are no occurrences.

**Syntax:**

```ldpl
GET INDEX OF <TEXT or TEXT-VAR> FROM <TEXT or TEXT-VAR> IN <NUMBER-VAR>
```

**Example:**

```ldpl
DATA:
	position IS NUMBER
PROCEDURE:
	GET INDEX OF "is" FROM "LDPL is nice!" IN position
	DISPLAY position CRLF
	# Will display 5.
```

## `COUNT _ FROM _ IN _`

The `COUNT - FROM - IN` statement counts all the appearances of a string in another string and stores that value in a NUMBER variable.

**Syntax:**

```ldpl
COUNT <TEXT or TEXT-VAR> FROM <TEXT or TEXT-VAR> IN <NUMBER-VAR>
```

**Example:**

```ldpl
DATA:
	count IS NUMBER
PROCEDURE:
	COUNT "the" FROM "the cat is called theodore" IN count
	DISPLAY count CRLF
	# Will display 2, as the can be found two times in that sentence.
```

## `SUBSTRING _ FROM _ LENGTH _ IN _`

The `SUBSTRING - FROM - LENGTH - IN` statement extracts parts of a string, beginning at the character at the specified position and storing in the destination TEXT variable the specified number of characters.

**Syntax:**

```ldpl
SUBSTRING <TEXT or TEXT-VAR> FROM <NUMBER or NUMBER-VAR> LENGTH <NUMBER or NUMBER-VAR> IN <TEXT-VAR>
```

**Example:**

```ldpl
DATA:
	foo IS TEXT
PROCEDURE:
	SUBSTRING "Hello there!" FROM 1 LENGTH 4 IN foo
	# This will extract 4 characters from position 1
	DISPLAY foo CRLF
	# Will display "ello"
```

## `TRIM _ IN`


The `TRIM - IN` statement removes whitespace from both sides of a string and stores the resulting string in a TEXT variable.

**Syntax:**

```ldpl
TRIM <TEXT or TEXT-VAR> IN <TEXT-VAR>
```

**Example:**

```ldpl
DATA:
	foo IS TEXT
PROCEDURE:
	TRIM "    hello there!         " IN foo
	DISPLAY foo CRLF
	# Will display "hello there!"
```

## `CONVERT _ TO UPPERCASE IN _`

The `CONVERT - TO UPPERCASE IN` statement converts all the characters in a string to uppercase and stores the resulting string in a TEXT variable.

**Syntax:**

```ldpl
CONVERT <TEXT or TEXT-VAR> TO UPPERCASE IN <TEXT-VAR>
```

**Example:**

```ldpl
DATA:
	greeting IS TEXT
PROCEDURE:
	CONVERT "hello there!" TO UPPERCASE IN greeting
	DISPLAY greeting CRLF
	# Will display "HELLO THERE!"
```

## `CONVERT _ TO LOWERCASE IN _`

The `CONVERT - TO LOWERCASE IN` statement converts all the characters in a string to lowercase and stores the resulting string in a TEXT variable.

**Syntax:**

```ldpl
CONVERT <TEXT or TEXT-VAR> TO LOWERCASE IN <TEXT-VAR>
```

**Example:**

```ldpl
DATA:
	greeting IS TEXT
PROCEDURE:
	CONVERT "HELLO THERE!" TO LOWERCASE IN greeting
	DISPLAY greeting CRLF
	# Will display "hello there!"
```

---

# Arithmetic

!!!Note
    For new code, `SET destination TO <expression>` supports typed, composable
    expressions and returning procedure calls. See
    [Expressions and returning sub-procedures](#expressions-and-returning-sub-procedures). `IN ... SOLVE`
    remains available for compatibility and simple numeric calculations.

!!!Note
    Starting on LDPL 5.2.1, all arithmetic statements also accept an IN-first synonym. This
    means that in addition to writing `ADD 1 AND 2 IN myVar`, you can now also write
    `IN myVar ADD 1 AND 2`.

## `IN _ SOLVE _`

The `IN - SOLVE` statement will solve a simple arithmetic expression and place the result in a NUMBER variable. Only `+`, `-`, `/`, `*` operators, NUMBER values, and TEXT values can be used in a MATH-EXPRESSION. Other LDPL arithmetic functions, like `floor` and `modulo`, are not supported by this statement and should be used as standalone statements. TEXT values will be implicitly converted to NUMBERs using the same algorithm as the one used in `store _ in _`.

Spaces **must** be used to separate numbers, variables and operators.

As in actual arithmetic, `*` and `/` have higher precedence than `+` and `-` , while parens `()` can be used to group expressions.

**Syntax:**

```ldpl
IN <NUMBER-VAR> SOLVE <MATH-EXPRESSION>
```

**Example:**

```ldpl
IN myNumVariable SOLVE 1 + 1
```

Will set the value of `myNumVariable` to `2`.

**Area of Circle:**

```ldpl
DATA:
Radius is NUMBER
Area is NUMBER

PROCEDURE:
DISPLAY "Enter Radius: "
ACCEPT Radius

IN Area SOLVE 3.14159 * (Radius * Radius)
DISPLAY "Area is: " Area CRLF
```

Outputs:

```text
Enter Radius: 0.5
Area is: 0.7853975
```

## `FLOOR`

The `FLOOR` statement rounds down the value of NUMBER-VAR to the nearest lower integer.

**Syntax:**

```ldpl
FLOOR <NUMBER-VAR>
```

## `CEIL`

The `CEIL` statement rounds up the value of NUMBER-VAR to the nearest higher integer.

**Syntax:**

```ldpl
CEIL <NUMBER-VAR>
```

## `FLOOR _ IN _`

The `FLOOR _ IN _` statement rounds down the value of NUMBER-VAR to the nearest lower integer
and stores the result in a NUMBER variable.

**Syntax:**

```ldpl
FLOOR <NUMBER-VAR> IN <NUMBER-VAR>
```

## `CEIL _ IN _`

The `CEIL _ IN _` statement rounds up the value of NUMBER-VAR to the nearest higher integer
and stores the result in a NUMBER variable.

**Syntax:**

```ldpl
CEIL <NUMBER-VAR> IN <NUMBER-VAR>
```

## `ADD _ AND _ IN _`

The `ADD` statement adds two NUMBER values and stores the result in a NUMBER variable.

**Syntax:**

```ldpl
 ADD <NUMBER-VAR or NUMBER> AND <NUMBER-VAR or NUMBER> IN <NUMBER-VAR>
```

## `SUBTRACT _ FROM _ IN _`

The `SUBTRACT` statement subtracts two NUMBER values and stores the result in a NUMBER variable.

**Syntax:**

```ldpl
 SUBTRACT <NUMBER-VAR or NUMBER> FROM <NUMBER-VAR or NUMBER> IN <NUMBER-VAR>
```

## `MULTIPLY _ BY _ IN _`

The `MULTIPLY` statement multiplies two NUMBER values and stores the result in a NUMBER variable.

**Syntax:**

```ldpl
 MULTIPLY <NUMBER-VAR or NUMBER> BY <NUMBER-VAR or NUMBER> IN <NUMBER-VAR>
```


## `DIVIDE _ BY _ IN _`

The `DIVIDE` statement divides two NUMBER values and stores the result in a NUMBER variable.

**Syntax:**

```ldpl
 DIVIDE <NUMBER-VAR or NUMBER> BY <NUMBER-VAR or NUMBER> IN <NUMBER-VAR>
```

## `MODULO _ BY _ IN _`

The `MODULO` statement calculates the remainder of the modulo operation between two NUMBER values and stores the result in a NUMBER variable.

**Syntax:**

```ldpl
 MODULO <NUMBER-VAR or NUMBER> BY <NUMBER-VAR or NUMBER> IN <NUMBER-VAR>
```


## `GET RANDOM IN _`

The `GET RANDOM` statement stores a random value between 0 \(inclusive\) and 1 \(noninclusive\) in a NUMBER variable.

**Syntax:**

```ldpl
GET RANDOM IN <NUMBER-VAR>
```

## `RAISE _ TO _ IN _`

The `RAISE <a> TO <b> IN <c>` statement calculates `a^b` and stores the result in `c`.

**Syntax:**

```ldpl
RAISE <NUMBER-VAR or NUMBER> TO <NUMBER-VAR or NUMBER> IN <NUMBER-VAR>
```

## `LOG _ IN _`

The `LOG _ IN _` statement calculates the natural logarithm of a NUMBER and stores the result in a NUMBER variable.

**Syntax:**

```ldpl
LOG <NUMBER-VAR or NUMBER> IN <NUMBER-VAR>
```

## `SIN _ IN _`

The `SIN _ IN _` statement calculates the sine of a NUMBER and stores the result in a NUMBER variable.

**Syntax:**

```ldpl
SIN <NUMBER-VAR or NUMBER> IN <NUMBER-VAR>
```

## `COS _ IN _`

The `COS _ IN _` statement calculates the cosine of a NUMBER and stores the result in a NUMBER variable.

**Syntax:**

```ldpl
COS <NUMBER-VAR or NUMBER> IN <NUMBER-VAR>
```

## `TAN _ IN _`

The `TAN _ IN _` statement calculates the tangent of a NUMBER and stores the result in a NUMBER variable.

**Syntax:**

```ldpl
TAN <NUMBER-VAR or NUMBER> IN <NUMBER-VAR>
```

## `INCREMENT _`

The `INCREMENT _` statement adds 1 to the value of a NUMBER variable.

**Syntax:**

```ldpl
INCREMENT <NUMBER-VAR>
```

## `DECREMENT _`

The `DECREMENT _` statement subtracts 1 from the value of a NUMBER variable.

**Syntax:**

```ldpl
DECREMENT <NUMBER-VAR>
```

---

# Lists

!!!Note
    While this section is up-to-date and complete, it has to be reformated
    to be easier on the eyes. All UPPERCASE statement names and code should
    be changed to lowercase.

## `FIND _ IN _ INTO _`

`FIND` stores the zero-based position of the first matching value, or `-1` if
the value is absent. The value must have exactly the list's element type.

```ldpl
FIND "cat" IN animals INTO position
```

## `REMOVE _ FROM _`

`REMOVE` deletes the first matching value. It does nothing when the value is
not present.

```ldpl
REMOVE "cat" FROM animals
```

## `SORT _`

`SORT` orders a list of numbers or text in ascending order.

```ldpl
SORT animals
```

## `REVERSE _`

`REVERSE` reverses a list of any element type in place.

```ldpl
REVERSE animals
```

## `PUSH _ TO _`

The `PUSH - TO` statement is used to add elements to a LIST. When you push an element to a LIST it is appended at the end of the list.

**Syntax:**

```ldpl
PUSH <NUMBER-VAR or NUMBER> TO <NUMBER-LIST>
PUSH <TEXT-VAR or TEXT> TO <TEXT-LIST>
```

**Example:**

```ldpl
DATA:
	foo IS TEXT LIST
PROCEDURE:
	PUSH "First index" TO foo
	PUSH "Second index" TO foo
```

In the above example, `foo` now contains the value `"First index"` at index `0` and the value `"Second index"` at index `1`.

## `CLEAR`

The `CLEAR` statement empties a LIST, thus deleting all its contents. The LIST itself is not deleted though, and can still be used and filled with new elements after a `CLEAR` statement has been executed.

**Syntax:**

```ldpl
CLEAR <LIST>
```

## `COPY _ TO _`

The `COPY - TO` statement copies all the elements of a LIST with their respective indices to another LIST **of the same type**. The original LIST is untouched, but the destination LIST is completely overwritten by the contents of the copied LIST and any elements that existed in it prior to the copy are deleted. In other words, the destination LIST is `CLEAR`ed before the copy.

**Syntax:**

```ldpl
COPY <TEXT-LIST> TO <TEXT-LIST>
COPY <NUMBER-LIST> TO <NUMBER-LIST>
```

**Example:**

```ldpl
DATA:
	foo IS TEXT LIST
	bar IS TEXT LIST
PROCEDURE:
	PUSH "Hello there!" TO foo
	PUSH "How are you?" TO foo
	COPY foo TO bar
	DISPLAY bar:0 " " bar:1 CRLF
	# Will display "Hello there! How are you?"
```

## `GET LENGTH OF _ IN _`

The `GET LENGTH OF - IN` statement stores the amount of elements stored in a LIST \(or, analogously, the length of the LIST\) into a numeric variable.

**Syntax:**

```ldpl
GET LENGTH OF <LIST> IN <NUMBER-VAR>
```

**Example:**

```ldpl
DATA:
	foo IS TEXT LIST
	count IS NUMBER
PROCEDURE:
	PUSH "Hello there!" TO foo
	PUSH "How are you?" TO foo
	STORE LENGTH OF foo IN count
	DISPLAY count CRLF
	# Will display 2
```

## `DELETE LAST ELEMENT OF _`


The `DELETE LAST ELEMENT OF` deletes the last element pushed to a LIST. If the LIST was empty, this statement does nothing.

**Syntax:**

```ldpl
DELETE LAST ELEMENT OF <LIST>
```

## `REMOVE ELEMENT AT _ FROM _`

The `REMOVE ELEMENT AT - FROM` statement deletes the element at the specified index from a LIST. If the index is out of bounds, this statement does nothing.

**Syntax:**

```ldpl
REMOVE ELEMENT AT <NUMBER-VAR or NUMBER> FROM <LIST>
```

**Example:**

```ldpl
DATA:
	foo IS TEXT LIST
PROCEDURE:
	PUSH "Hello there!" TO foo
	PUSH "How are you?" TO foo
	REMOVE ELEMENT AT 0 FROM foo
	DISPLAY foo:0 CRLF
	# Will display "How are you?"
```

---

# Maps

!!!Note
    While this section is up-to-date and complete, it has to be reformated
    to be easier on the eyes. All UPPERCASE statement names and code should
    be changed to lowercase.

## `CLEAR`

The `CLEAR` statement empties a MAP, thus deleting all its contents. The MAP itself is not deleted though, and can still be used and filled with new elements after a `CLEAR` statement has been executed.

**Syntax:**

```ldpl
CLEAR <MAP>
```

## `COPY _ TO _`

The `COPY - TO` statement copies all the elements of a MAP with their respective keys to another MAP **of the same type**. The original MAP is untouched, but the destination MAP is completely overwritten by the contents of the copied MAP and any elements that existed in it prior to the copy are deleted. In other words, the destination MAP is `CLEAR`ed before the copy.

**Syntax:**

```ldpl
COPY <TEXT-MAP> TO <TEXT-MAP>
COPY <NUMBER-MAP> TO <NUMBER-MAP>
```

**Example:**

```ldpl
DATA:
	foo IS TEXT MAP
	bar IS TEXT MAP
PROCEDURE:
	STORE "Hello there!" IN foo:0
	STORE "How are you?" IN foo:7
	COPY foo TO bar
	DISPLAY bar:0 " " bar:7 CRLF
	# Will display "Hello there! How are you?"
```


## `GET KEY COUNT OF _ IN _`

The `GET KEY COUNT OF - IN` statement stores the amount of elements \(or, analogously, keys\) stored in a MAP into a numeric variable.

**Syntax:**

```ldpl
GET KEY COUNT OF <MAP> IN <NUMBER-VAR>
```

**Example:**

```ldpl
DATA:
	foo IS TEXT MAP
	count IS NUMBER
PROCEDURE:
	STORE "Hello there!" IN foo:0
	STORE "How are you?" IN foo:7
	GET KEY COUNT OF foo IN count
	DISPLAY count CRLF
	# Will display 2
```


## `GET KEYS OF _ IN _`

The `GET KEYS OF - IN` statement stores all the keys of a MAP into a TEXT LIST. Say you have a MAP with keys `0`, `"cat"` and `"dog"`. The elements these keys point to are not important. Using the `GET KEYS OF` statement, you can copy the keys of this MAP to a LIST. Thus, the resulting LIST will \(for example\) have the value `0` at index 0, the value `"cat"` at index 1 and the value `"dog"` at index 2. This statement is thus used to find all the keys of a particular MAP.

**Syntax:**

```ldpl
GET KEYS OF <MAP> IN <TEXT-LIST>
```

**Example:**

```ldpl
DATA:
	foo IS TEXT MAP
	bar IS TEXT LIST
PROCEDURE:
	STORE "Hello there!" IN foo:0
	STORE "How are you?" IN foo:7
	STORE "I like cats" IN foo:"cat"
	STORE "I love dogs" IN foo:"dog"
	STORE "LDPL is nice" IN foo:3
	GET KEYS OF foo IN bar
```

At the end of the execution of the previous excerpt of code, the `TEXT LIST` called `bar` will contain the values `"0"`, `"7"`, `"cat"`, `"dog"` and `"3"` at indexes that are consecutive integers starting at zero.


---

# Time

## `WAIT _ MILLISECONDS` / `WAIT _` /  `SLEEP _`

The `WAIT` (or `SLEEP`) statement pauses the execution of a program for the given number of milliseconds.

**Syntax:**

```ldpl
WAIT <NUMBER or NUMBER-VAR> MILLISECONDS
# or
WAIT <NUMBER or NUMBER-VAR>
# or
SLEEP <NUMBER or NUMBER-VAR>
```

## `get year in _`

The `get year in _` stores the current year number in the passed number variable.

**Syntax:**

```ldpl
get year in <number-var>
```

## `get month in _`

The `get month in _` stores the current month number (1 - 12) in the passed number variable.

**Syntax:**

```ldpl
get month in <number-var>
```

## `get day in _`

The `get day in _` stores the current day of the month (1 - 31) in the passed number variable.

**Syntax:**

```ldpl
get day in <number-var>
```

## `get hour in _`

The `get hour in _` stores the current hour in the passed number variable.

**Syntax:**

```ldpl
get hour in <number-var>
```

## `get minutes in _`

The `get minutes in _` stores the current minutes in the passed number variable.

**Syntax:**

```ldpl
get minutes in <number-var>
```

## `get seconds in _`

The `get seconds in _` stores the current seconds in the passed number variable.

**Syntax:**

```ldpl
get seconds in <number-var>
```

## `get epoch in _`

The `get epoch in _` stores the current Unix time (the number of seconds that
have elapsed since the Unix epoch, that is the time 00:00:00 UTC on 1 January
1970) in the passed number variable.

**Syntax:**

```ldpl
get epoch in <number-var>
```

## `get elapsed milliseconds in _`

The `get elapsed milliseconds in _` stores the number of elapsed milliseconds since the program start in the passed number variable.

**Syntax:**

```ldpl
get elapsed milliseconds in <number-var>
```

---

# Safe Error Handling

`TRY`, `ON ERROR`, and `END TRY` provide structured handling for LDPL
operations that report failures through `ERRORCODE` and `ERRORTEXT`.

```ldpl
TRY
    LOAD FILE filename IN contents
    DISPLAY contents
ON ERROR
    DISPLAY "Could not load the file: " errortext LF
END TRY
```

Entering `TRY` clears any previous error. After each statement in its body,
LDPL checks `ERRORCODE`; a nonzero value skips the remainder of the body and
enters `ON ERROR`. The handler can inspect both predefined error variables.
Leaving `END TRY` normally marks the error as handled and clears them.

Use `RAISE ERROR <text>` to create an error explicitly:

```ldpl
TRY
    RAISE ERROR "The operation is not available."
ON ERROR
    DISPLAY errortext LF
END TRY
```

Handlers may be nested. `RAISE ERROR` without a message is valid only in an
`ON ERROR` block and re-raises the current error to the next enclosing handler.

```ldpl
TRY
    TRY
        LOAD FILE filename IN contents
    ON ERROR
        DISPLAY "Adding context before re-raising." LF
        RAISE ERROR
    END TRY
ON ERROR
    DISPLAY "Final handler: " errortext LF
END TRY
```

This mechanism handles errors represented by `ERRORCODE` and errors raised
explicitly. Fatal runtime violations—including out-of-range list access—still
terminate the program, as do exceptions thrown directly by C++ extensions.

---

# C++ extensions

## About C++ Extensions

**C++ extensions** are packages of code written in C++ that can interface with LDPL
code and be added to your LDPL projects.

Because LDPL programs compile down to C++, there is no need for a translation layer or bridge: extensions can be included directly into LDPL programs and manipulate, share, and access subprocedures and variables natively. All that's needed is a few naming conventions on the C++ side and the use of the `external` syntax for variables and subprocedures on the LDPL side. External variable and sub-procedure naming conventions are explained in detail in the **Naming Schemes** section of this documentation.

Extensions contain sub-procedures and variables that are considered to be _external_.
This means that they are not part of an LDPL source code and thus must be accessed and called in a different way to what you might be used to. **External sub-procedures** should be called using the `call external` statement. While it is explained in greater detail in the **Control Flow Statements** section of this documentation, the statement works just like the normal `call` statement with the exception that it doesn't accept parameters.

```c++
// In C++
void CPPFUNCTION(){
    //...
}
```

```ldpl
# In LDPL
call external cppFunction
```

**External variables** (declared in a C++ file) should be **re-declared** again in your LDPL data section with the same type they have in the C++ file, appending to their type the `extenal` keyword. This allows programmers to extend LDPL with new features or to wrap 3rd party libraries and re-use their functionality.

```c++
// In C++
ldpl_number MYNUMBER = 9;
```

```ldpl
# In LDPL
data:
myNumber is external number
```

This will be explained in greater detail in the following sections.

## Writing C++ Extensions

If LDPL lacks some feature that C++ might offer, for example graphics or networking,
you might find yourself in the need of writing a C++ extension (provided an extension
for what you are looking for has not been already written, of course).

Extensions can create variables and functions that are accessible from LDPL through the `call external` and `external` data type keyword, as explained in the previous section. Typically, all you need is a single `.cpp` file that you include from your LDPL source using the `extension` keyword (explained in the **Code Structure** section of this documentation), but you may also include `.o` files, `.a` files, or any combination of them all.

### Functions

To create a function in C++ that can be called from an LDPL program, you must follow four rules:

1. The function type must be `void(void)`, ex: `void MY_FUNC();`
2. The function name must conform to LDPL's external identifier naming conventions explained in the **Naming Schemes** section of this documentation.
3. The function must not take any parameters.
4. The function must not return any values.

Because LDPL does not _know_ the name of any variables or functions declared in non-LDPL files, it allows the programmer to call any function or variable, existing or not, by using the `external` syntax. If the variable or function you are trying to access does not exist, the C++ linker will throw a nasty error. Also, all C++ variable and function names must contain only `A-Z`, `0-9`, and the `_` character. Every character on the LDPL side will be converted to upper case, and non alpha-numeric characters will be converted to an underscore \(`_`\) when referencing the C++ side (again, as stated in the **Naming Schemes** section of this documentation).

**Example:**

For example, this function in a file called **add.cpp**

```cpp
void PROMPT_ADD()
{
  int a, b, sum;
  cout << "1st number: ";
  cin >> a;
  cout << "2nd number: ";
  cin >> b;
  cout << "sum: " << sum << end;
}
```

can be accessed from LDPL in the following way

```ldpl
external "add.cpp"

procedure:
    call external prompt_add
```

### Variables

To create a variable in a C++ extension that can be accessed from LDPL code, you must follow two rules:

1. The variable's name must conform to the LDPL external identifier naming convention stated in the **Naming Schemes** section of this documentation.
2. The C++ type of the variable must match the type used by LDPL for the data type represented by that variable.

The first rule should be familiar from the previous section: all C++ variable and function names must contain only `A-Z`, `0-9`, and the `_` character. Everything else on the LDPL side will get converted to an underscore \(`_`\).

For the second rule, the LDPL compiler provides the data types `ldpl_number`, `ldpl_text`, `ldpl_list<T>` and `ldpl_map<T>`. These will be explained in greater detail in the next section.

**Example:**

Declaring variables is easy on the C++ side:

```cpp
ldpl_text NAME;
ldpl_number AGE;
ldpl_text STREET_ADDRESS;
```

These will be available to an LDPL program when declared as external in its `data:` section:

```ldpl
data:
    name is external text
    age is external number
    street_address is external text
```

### The LDPL Data Types

The LDPL compiler provides the data types `ldpl_number`, `ldpl_text`, `ldpl_list<T>` and `ldpl_map<T>`. To use
them, just use them as if they were declared and the LDPL compiler will add the declarations and definitions for you
once the extension is compiled.

 * The `ldpl_number` data type is just a rename for `double`.
 * The `ldpl_text` data type is a special UTF-8 string class used just like the regular C++ `std::string` class, with the exception that if you want to get an `std::string` from an `ldpl_text` you can call the `ldpl_text` method `ldpl_text::str_rep()` to get the `std::string` representation of an `ldpl_text`. Just like you would use `std::string::c_str()` to get the C `char*` representation of an `std::string`.
 * The `ldpl_list<T>` data type represents an `std::vector` with a special `[]` operator overload.
 * The `ldpl_map<T>` data type represents an `std::unordered_map` with special `[]` operator overloadings.

You can read the definition of these data types on the [ldpl_lib.cpp](https://github.com/Lartu/ldpl/blob/master/src/ldpl_lib.cpp) file of the LDPL source repository.

### Accessing Variables in C++ Functions

Since LDPL and C++ are using the same variable when you use the `external` keyword (say, for example, `MY_VAR` in C++ and external `my-var` in LDPL), any changes you make to the content of said variables are shared. Use them just like you would use any regular variable, both in C++ and LDPL.

```cpp
ldpl_number A, B, SUM;
void ADD()
{
    SUM = A + B;
}
```

```ldpl
data:
    a is external number
    b is external number
    sum is external number

procedure:
    store 100 in a
    store 250 in b
    call external add
    display sum lf
```

Building and running this program will print `350`.

## Building C++ Extensions

Extensions are easy to build: when compiling your LDPL program, use the `extension` keyword (explained in detail in the **Code Structure** section of this documentation) to add `.cpp` files, `.o` files, or `.a` files to your LDPL project. They will be included in your program and become available using the `external` statements.

If your C++ extension files require extra flags to be passed to the C++ compiler in order to compile \(for example, `-lSDL` when working with SDL\) you can use the `flag` statement (explained in detail in the **Code Structure** section of this documentation) to pass flags to the C++ compiler.

    :::ldpl
    external "otherFile.cpp"
    flag "-fpermisive"
    flag "-lSDL2"
    data:
        #...
    procedure:
        #...

## "Hello World" C++ Example

File **simple.cpp**:
```cpp
#include <iostream>
void SIMPLE(){
        std::cout << "Very simple!" << std::endl;
}
```

File **simple.ldpl**:
```ldpl
extension "simple.cpp"

procedure:
call external simple

```

Console:

```bash
$ ldpl simple.ldpl
LDPL: Compiling...
* File(s) compiled successfully.
* Saved as simple-bin
$ ./simple-bin
Very simple!
```

## External Sub-procedures

Sometimes when writing C++ Extensions you'll find yourself in the need of declaring a function in C++ but coding it in LDPL. This is the opposite of writing C++ functions and calling them from LDPL, it's writing LDPL sub-procedures and calling them from C++.

These C++ callable sub-procedures are called **external sub-procedures**, as they can be called from an external medium.

In order to declare an external sub-procedure, you must first forward-declare it in your C++ source code. Say, for example, that you want to declare a sub-procedure called `helloWorld`. In your C++ you should write the following line:

```cpp
void HELLOWORLD();
```

Note that external sub-procedures **cannot receive any kind of parameters** and must be declared as `void`. You may then call the external sub-procedure from C++ code like this:

```cpp
int myCPPFunction(){
  HELLOWORLD();
  return 1;
}
```

Once that's taken care of, you can declare your external sub-procedure as any other sub-procedure in LDPL by prepending the identifier `external` to the sub-procedure declaration:

```ldpl
external sub-procedure myExternalSub
    #...
end sub-procedure
```

or just

```ldpl
external sub myExternalSub
    #...
end sub
```

These sub-procedures can be called from LDPL like you would call any other sub-procedure, but their names must follow the external identifier naming scheme detailed in the **Naming Schemes** section of this documentation as any other C++ interfacing identifier.


## External Variables

Variables defined in extensions can be accessed by prefacing their data type declaration with the `external` keyword. This must occur in the **data** section of your LDPL code. Once an external variable is declared, it can be used just like any other LDPL variable.

**Syntax:**

```text
<variable> is external <data type>
```

**Example:**

```ldpl
data:
    rl-prompt is external text
    window.size is external number
```


