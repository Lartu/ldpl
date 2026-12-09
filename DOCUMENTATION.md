# LDPL Documentation

Complete single-file language guide and reference.

## Contents

- [Introduction and compiler](#introduction)
- [Your first program](#your-first-program)
- [Reading older LDPL programs](#reading-older-ldpl-programs)
- [Source code structure](#ldpl-source-code-structure)
- [Naming](#naming)
- [Data and variables](#data-and-variables)
- [Constants](#constants)
- [Structures](#structures)
- [Procedures](#procedures)
- [Expressions and returning sub-procedures](#expressions-and-returning-sub-procedures)
- [Control flow](#control-flow-statements)
- [Parallel work](#parallel-work)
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

Hello there! LDPL is a small, compiled language that borrows the plain-English
style of COBOL. You can start with a few lines and build up to programs with
several files. This handbook follows the 5.2 development version in this
repository.

New here? Try the greeting below. Looking for a particular statement? The
contents will take you to the right chapter.

![Ludiplis with the LDPL handbook](images/reference-logo.png)

The LDPL community put this handbook together to teach the language and
describe how it works. Corrections and questions are welcome. See the
[contributor guide](CONTRIBUTING.md) if you'd like to help.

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
commands. If you still need to install LDPL, see the [installation guide](README.md#installing-ldpl).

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
The executable is saved beside the source file by default. For instance,
`ldpl ./examples/hello.today.ldpl` produces `./examples/hello.today-bin`.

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

---

# LDPL Source Code Structure

## Case Sensitivity

LDPL is a **case-insensitive** language. This means that variables and statements
that consist of the same characters are understood to be the same variable
or statement regardless of their case. For example, in other languages the
variables `foo` and `FOO` would represent two different variables, but in
LDPL they are **the same one**. This same thing happens with statements. For
LDPL it's the same if you write `display` or `dIsPlAy` (but please don't do so).

> [!WARNING]
> LDPL ignores case for ASCII letters. Use the same spelling and case for
> names with accented or other non-ASCII letters.

## Comments
Comments start with a hash symbol ('#') outside quoted text and can be placed both
on their own line or at the end of a line that already contains a statement.
Everything after the hash is considered to be part of the comment and,
therefore, not executed.

```ldpl
data:
    # This won't be executed
    # This won't be either
PROCEDURE
    # This line won't be interpreted
```

## Data and Procedure Sections
LDPL was designed to be a rigidly structured programming
language and, as such, variable declarations and the remaining code procedures
are separated into two different, mutually exclusive sections within every
source file: the `DATA:` section and the `PROCEDURE` section.

```ldpl
data:
    # Variables go here
PROCEDURE
    # The rest of the code goes here
```

Variable declarations should be placed within the **data** section, while the
rest of the code should be placed inside the **procedure** section. Further
sub-procedures should be placed also within the **procedure** section, inside their
own **sub-procedure** subsections.

The **data** section may be obviated if no variables are used.

If your project consists of multiple LDPL source files, give each file a
procedure section. Each file can also have its own data section.

> [!TIP]
> When writing `DATA:`, `PROCEDURE`, `PARAMETERS:` and `LOCAL DATA:`, you can
> also use the synonyms `-- DATA --`, `-- PROCEDURE --`, `-- PARAMETERS --` and
> `-- LOCAL DATA --`.

## Including More Source Files

For a new project with several files, try [modules](#modules). They give each
imported file its own namespace. Use **include** when you want the files to
share the same namespace. For example, say you have two sources:

```ldpl
# This is 'firstSource.ldpl'
PROCEDURE
    call someSubprocedure
```

and

```ldpl
# This is 'includedFile.ldpl'
PROCEDURE
    sub someSubprocedure
        display "Hi there!"
    end sub
```

You can import the second source into the first one in order to create one
big source file like this:

```ldpl
# This is 'firstSource.ldpl'
include "includedFile.ldpl"
PROCEDURE
    call someSubprocedure
```

When you run the code above, it will print

```text
Hi there!
```

using the sub-procedure `someSubprocedure` included from the second file.

The location where the included files are searched for is relative to the file
that includes them. You may include as many files as you like.

Put `include` before the **data** and **procedure** sections.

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

```ldpl
flag "-lSDL"
flag "-fpermissive" # you can pass as many flags as you want
data:
    #...
PROCEDURE
    #...
```

Often, different operating systems require different flags. In those cases,
you can restrict the `flag` statement to a particular OS:

```ldpl
flag "-O3"
flag linux "-lncursesw"
flag macos "-lncurses"
flag macos "-D_XOPEN_SOURCE_EXTENDED" # multiple flags per OS are permitted
data:
    #...
PROCEDURE
    #...
```

> [!TIP]
> The compiler recognizes `LINUX`, `MACOS`, `BSD`, and `EMSCRIPTEN` in
> platform-specific flags. Android builds that define `__linux__` use
> `LINUX` in this version.

The `flag` statement can only be used **before** the **data** section.

## C++ Extension Including

Extensions are C++ source files that you can compile along your LDPL source
in order to extend the language, as stated above. If you want to include an
extension, you may use the `extension` statement. For example:

```ldpl
extension "someDirectory/someFile.cpp"
flag "-O3"
data:
    #...
PROCEDURE
    #...
```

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
* Variables and sub-procedures cannot be called `LF` or `CR`. LDPL turns
  them into `"\n"` and `"\r"` respectively.
* Variables and sub-procedures cannot be called `+` nor `-` nor `*` nor `/` as
these characters are used in mathematical expressions.

A hyphen inside a name is fine. In an expression, write `price - discount`
for subtraction and `price-discount` for a single name. When choosing names
for use in expressions, letters, numbers, underscores, and hyphens work well.


> [!WARNING]
> External Identifiers follow different naming rules. Please check the
> **External Identifier Naming Scheme** section for more information.

## Label Naming Schemes

Labels are identifiers used alongside the `label` statement.
Labels in LDPL may not be empty strings and may contain any character except spaces and
`"` (double quotes). Labels cannot be named `CRLF` nor `LF` for the same reasons explained in
the section above.

## External Identifier Naming Schemes

> [!TIP]
> This section talks about identifier naming schemes for **C++ Extensions**. If
> you have not read the section on C++ Extensions yet, ignore this and then come
> back later.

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

> [!WARNING]
> Note that this conversion scheme may cause collisions.
> All of the following LDPL variables will be converted to `ONE_TWO:`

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

```ldpl
data:
```

On every line within the data section (that is, on every line after the `data:`
keyword and before the `procedure` keyword) one and only one variable can be
declared.

The syntax for declaring a variable in LDPL is:

```ldpl
variable-name is data-type
```

**Variable naming schemes** and **data types** will be explained later on this
document.

A data section can contain variable and constant declarations, comments, and
empty lines. An example data section may end up looking like this:

```ldpl
data: # this is an example data section
    foo is number
    bar is text map

    # foobar is my number list
    foobar is number list
```

## Variable Data Types

LDPL natively supports the scalar **number** and **text** data types. It also
supports **maps**, **lists**, and [structures](#structures). A list or map
can hold numbers, text, structures, or other collections.

Variables may be declared, as stated above, using the syntax:

```ldpl
variable-name is data-type
```

within the data section. The name of a data type is composed of either a scalar
data type name (**number** or **text**) or a container type plus one or more
scalar or container type names. For example:

```ldpl
foo is number
bar is text
foobar is map of lists of text
```

In the case above, **foobar** is a **map of lists of text values**.

### The Number Data Type

The **number** data type holds whole numbers and fractions. LDPL can store
and calculate with large whole numbers. Fractions and division use
double-precision floating point and can round.

Both variables and numeric constants can be members of the number type.

Valid number literals must begin with a decimal value (for example 5 or 0.12,
.12 wouldn't be a valid number) and may be preceded by a minus sign for
negative numbers (-5, -567.912). Numbers may not be preceded by a plus sign
(+5 is not a valid number literal). The literal -0 is implicitly transformed
into 0.

```ldpl
-231897.123 # is an example number
```

### The Text Data Type

The **text** data type, as its name suggests, represents alphanumeric strings.
In the interest of supporting as many locales as possible, texts should be utf-8
encoded to be compatible with Unicode. A text maximum length for text values is
explicitly not defined and it should be limited only by the amount of available
memory on the system. Strings in LDPL are enclosed between two "quotes".

```ldpl
"This is an example string!"
```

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

```text
hello,
world
```

when printed to the console.

### The List Data Type

The **list** data type is a collection of number or text values, or containers
of possibly more containers of said types. Values can be pushed to lists and
then be accessed and modified using the `:` operator. List indexes consist of
integer numbers. The first index of a list is index 0, and the rest count up to
the length of the list minus one.

All items in a list have the one type you declared. For example, a
`NUMBER LIST` holds numbers, and a `LIST OF Person` holds `Person` structures.

```ldpl
data:
    foo is number list # This is a list

PROCEDURE
    push 10 to foo
    display foo:0 lf
```

> [!NOTE]
> The `display` statement prints values to the screen. In this example,
> `display foo:0 lf` prints the item at index `0` followed by a line break.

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

```ldpl
data:
  myList is number list
PROCEDURE
  push 10 to myList # 10 is stored in index 0 of myList
  push 20 to myList # 20 is stored in index 1 of myList
  push 30 to myList # 30 is stored in index 2 of myList
```

Values in lists can be stored and accessed just like any other variable
(see `IN destination STORE value`) using the `:` operator.
This operator indicates what index of the list we are writing to or reading
from. Here we declare a `number list` and store the values `5` and `-10.2` in
it, and then replace the number `5` by the number `890`:

```ldpl
data:
  myList is number list
PROCEDURE
  push 5 to myList
  # 5 is stored in index 0 of myList
  push -10.2 to myList
  # -10.2 is stored in index 1 of myList
  in myList:0 store 890
  # We store 890 in index 0 of myList, thus replacing the 5
```

> [!NOTE]
> `PUSH` adds a value at the end of a list. `IN destination STORE value` puts
> a value in a variable or replaces an existing list item.

Please note that as a list is **variable** that's a collection of values, a
single index of a list is a variable in itself. This means that any subindex
of a list that resolves to a scalar value be used in any position where you
could use a variable of the same type of that value. So, if you have something
like this:

```ldpl
in <number-variable> store <number-variable or number>
```

You could use a `number list` with a defined sub-index \(for example, in the
example above, `myList:0`\) where it says number-var, just like in
the `STORE` examples above.

In the **list statements** section, you'll find a collection of statements that
can be used to work with lists.

### The Map Data Type

The **map** data type is a collection of values looked up by key. Maps
superficially resemble lists but with fundamental differences. The biggest one
is that any number or string in LDPL may be used as an array index, not just
consecutive integers. Also, values in maps have no order.

```ldpl
data:
    foo is number map # This is a map

PROCEDURE
    in foo:"hi there!" store 19
    display foo:"hi there!" lf
```

All values in a map have the one type you declared. Map keys are stored
as text, including numeric keys after conversion.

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
(see `IN destination STORE value`) using the `:` operator.
This operator indicates what key of the map we are writing to or reading from.
Here we declare a `number map` and store the values `5` and `-10.2` in the
keys `1` and `5`, respectively.

```ldpl
data:
  myMap is number map
PROCEDURE
  in myMap:1 store 5 #Stores 5 in key 1 of myMap
  in myMap:5 store -10.2 #Stores -10.2 in key 5 of myMap
```

As stated before, map keys don't always have to be constant numbers.
They can also be number variables, text and text variables, or even sub-indexes
of lists or elements from other maps. For example:

```ldpl
data:
  myMap is number map
  myOtherMap is number map
  myVar is number

PROCEDURE
  in myVar store 17
  in myMap:"hello" store 1
  #Stores 1 in key "hello" of myMap
  in myMap:myVar store 7
  #Stores 7 in a key equal to the current value of myVar
  in myMap:myOtherMap:4 store 3
  #Stores 3 in a key of equal value to the key of myMap with value equal to
  #key 4 of myOtherMap
```

In fact, when you use a number value as a subindex for a map, it is silently
casted into a text value. For example, `myMap:1` will be interpreted \(an thus,
the same\) as `myMap:"1"`.

Please note that as a map is **variable** that's a collection of values,
a single key of a map is a variable in itself. This means that any key of a
map that resolves to a scalar value can be used in any position where you could
use a variable of the same type of that value. So, if you have something like
this:

```ldpl
in <number-var> store <number-var or number>
```

You could use a `number map` with a particular key where it says number-var,
just like in the `STORE` examples above
\(for example `myMap:"hello"`\).

As you'll see in the **Default Variable Values** section, you can access
undeclared keys of a map, just like if they were declared.
See the following example:

```ldpl
data:
  myMap is number map
PROCEDURE
  display myMap:99
```

In the example above, `0` will be printed and no errors displayed during
compilation, even though the key `99` of `myMap` hasn't been explicitly
declared. This is because when you try to access an element that hasn't
been declared yet, LDPL declares it for you and initializes it to its type
default value.

This is handy, but just reading a missing key adds it to the map. To check
whether a key exists before reading it, use `IF key IN myMap THEN`.

In the **map statements** section, you'll find a collection of statements that
can be used to work with maps.

> [!WARNING]
> In older versions of LDPL, **map**s were called **vector**s.
> Starting from LDPL 3.1.0 Diligent Dreadnoughtus, they have been renamed
> to reflect the real data structure they represent. While it might still be
> possible to call them vectors in older code, use `MAP` in new programs.

## Multicontainers

As stated before, _"The name of a data type is composed of either a scalar
data type name (**number** or **text**) or a container type plus one or more
scalar or container type names."_ This means that you can declare variables like:

```ldpl
myVariable is list of lists of text
myOtherVariable is map of lists of maps of maps of lists of maps of numbers
pleaseStop is list of maps of maps of lists of maps of maps of maps of lists of lists of maps of lists of lists of text
```

These variables are called **multicontainers**. Multicontainers hold other
containers, which can hold more containers or scalar values to an arbitrary
depth. For example, a `map of lists of text` is a **map** that holds **lists**
of **text** values. You may access a value stored in a `map of lists of text`
like so:

```ldpl
display foo:"hi":0
```

where `hi` is the key used to access a list stored in the map, and `0` the
index used to access a text value stored in the list that was stored in the
map.

Use `PUSH LIST` or `PUSH MAP` to add an empty collection, or pass a value
of the matching type to `PUSH` to add a copy:

```ldpl
data:
    listOfMaps is list of maps of texts
    listOfLists is list of lists of texts
PROCEDURE
    push map to listOfMaps
    in listOfMaps:0:"hi!" store "Hello!"
    # Pushes a map to listOfMaps and then stores
    # the value "Hello!" in the key "hi!" of the pushed map
    push list to listOfLists
    push "Hello!" to listOfLists:0
    # Pushes a list to listOfLists and then pushes
    # the value "Hello!" at index 0 of the pushed list
```

These will be explained in more detail in their respective sections.

The LDPL compiler supports plural data-type names, as shown above. One can
use `numbers` instead of `number`, `texts` instead of `text`,
`lists` instead of `list` and `maps`
instead of `map`. A `list of list of number` is the same as a `list of lists of numbers`.

> [!NOTE]
> In LDPL 4.3, multicontainers were introduced with a right-to-left syntax.
> A `map of list of text` was defined as `text list map`. This syntax is
> still supported.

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
 * **Maps** start empty. Newly accessed keys get their value type's default.
 * **Structures** start with the default value of each field.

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

> [!TIP]
> Given that `argv` is a **text list**, the values passed as arguments are
> always stored as **text**, even numbers.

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

> [!WARNING]
> When handling error checks, please bear in mind that the content of the
> `errortext` variable may change in future releases of LDPL. The value
> stored in `errorcode`, however, will not change and so that's the value
> that should be used to check whether an operation ran successfully or not.

---

# Constants

A constant is a name for a value that stays the same. Put it in `DATA:`
and give it a literal number or quoted text.

```ldpl
DATA:
    MAXIMUM-RETRIES IS CONSTANT NUMBER WITH VALUE 5
    APPLICATION-NAME IS CONSTANT TEXT WITH VALUE "Dino Mail"

PROCEDURE
    PRINT APPLICATION-NAME " will try up to " MAXIMUM-RETRIES " times."
```

Read a constant as you would any other value. To change it, edit its
declaration. Assigning to it, reading input into it, or using it as a
loop counter is a compile error.

An ordinary `CALL` can receive a constant as a temporary copy. A
[returning sub-procedure](#expressions-and-returning-sub-procedures) can receive a constant by value.
A parameter explicitly declared `REFERENCE` needs a writable variable.

---

# Structures

When a few pieces of information belong together, give them a home.
A structure lets you keep a person's name, age, and address together.
Declare the structure before `DATA:` and `PROCEDURE`.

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
IN alice:name STORE "Alice"
IN alice:address:city STORE "Córdoba"
PUSH alice TO people
IN directory:"alice" COPY alice
PRINT people:0:address:city
PRINT directory:"alice":name
```

Put the declarations and data section in one file, then put those
instructions under `PROCEDURE`. It prints `Córdoba` and `Alice` on
separate lines.

Field names are checked at compile time. Selecting an unknown field or using a
field with an incompatible statement produces an LDPL compiler error.

## Copying and comparing

`COPY` copies a complete structure by value. The source and destination must
have exactly the same structure type. Nested structures and containers are
copied as well, so later changes to the source do not change the copy.

```ldpl
IN another-person COPY alice
IN directory:"alice" COPY alice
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
IN directory:"alice" COPY alice
```

Structures can be procedure parameters and local variables. An ordinary
sub-procedure receives a structure variable by reference, so it can change
that variable:

```ldpl
SUB-PROCEDURE HAVE-BIRTHDAY
PARAMETERS:
person IS Person
LOCAL DATA:
new-age IS NUMBER
PROCEDURE
IN new-age ADD person:age AND 1
IN person:age STORE new-age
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

Here's what that looks like with the variables declared above it:

```ldpl
DATA:
    foo IS NUMBER
    bar IS MAP OF TEXT

PROCEDURE
    IN foo STORE 5
    IN bar:"hi" STORE "hi there"
```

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

```ldpl
sub-procedure procedureName
    parameters:
        # parameters go here
    local data:
        # local variable declarations go here
    PROCEDURE
        # code goes here
end sub-procedure
```

Or you may, as stated, use the shorter version:

```ldpl
sub procedureName
    parameters:
        # parameters go here
    local data:
        # local variable declarations go here
    PROCEDURE
        # code goes here
end sub
```

In context, the full declaration of a sub-procedure looks like this:

```ldpl
data:
    # ...
PROCEDURE
    # ...
    sub mySubprocedure
        parameters:
            # ...
        local data:
            # ...
        PROCEDURE
            # ...
    end sub
```

The **parameters** and local **data** sub-sections are optional (more on these
later). If you decide to not include any of those sub-sections, you can skip
the **procedure** tag altogether and just go ahead writing your code like this:

```ldpl
sub someOtherSub
    display "Hello there!" lf
end sub
```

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

```ldpl
data:
    executions is number
PROCEDURE
    sub myRecursiveSub
        local data:
            myLocalVar is number
        PROCEDURE
            in executions solve executions + 1
            if executions is equal to 3 then
                return # We don't want this to run forever!
            end if
            display "[myLocalVar starts at " myLocalVar "!"
            in myLocalVar store executions
            call myRecursiveSub
            display "I'm execution n°" myLocalVar "!]"
    end sub

    call myRecursiveSub
```

That weird recursive function displays the following output:

```text
[myLocalVar starts at 0![myLocalVar starts at 0!I'm execution n°2!]I'm execution n°1!]
```

> [!TIP]
> Most of the statements used in this example will be explained later.
> Don't feel bad if you don't yet understand completely what that sub-procedure
> does.

Variables declared within the **parameters** sub-section are quite different.
When calling sub-procedures using the `call` statement, you may also use the
optional `with` keyword to specify values to be passed to the sub-procedure.
The variables declared in the **parameters** sub-section will take these values,
following the order they were declared in.

For example, if you declare a sub-procedure like this:

```ldpl
sub addTwoNumbers
    parameters:
        a is number
        b is number
        c is number
    PROCEDURE
        # ...
end sub
```

You may then call it like this:

```ldpl
call addTwoNumbers with 5, 6, 7
```

And `a` will take the value 5, `b` the value 6 and `c` the value 7.

While this is fine, it gets more powerful when using variables instead of
fixed values. LDPL is a pass-by-reference language. This means that if you
pass a variable to a sub-procedure with the `with` keyword and its value is
assigned to a parameter variable, if you modify that parameter variable the
original variable will be modified as well. Let's see an example:

```ldpl
data:
    result is number

PROCEDURE
    sub addTwoNumbers
        parameters:
            a is number
            b is number
            c is number
        PROCEDURE
            in c add a and b
    end sub

    # the variable result is initialized to 0 by default
    call addTwoNumbers with 4, 5, result
    display "The result is: " result "." lf
```

> [!TIP]
> Read `in c add a and b` as “put the sum of `a` and `b` in `c`.”


That code displays the following text:

```text
The result is: 9.
```

This is because, as we called the variable with a variable as a parameter
(`call addTwoNumbers with 4, 5, result`, **result** is the variable here) it was
*somewhat* aliased to the local parameter variable `c` and, thus, when we
solved `a + b` in `c`, we stored the result of `a + b` in `result`.

Passing a variable by reference lets your sub-procedure change it, as shown
above. When you'd like a sub-procedure to give you a value you can use in
a calculation, see [returning sub-procedures](#expressions-and-returning-sub-procedures).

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

Comparisons use `=`, `<>`, `<`, `>`, `<=`, and `>=`. Use `NOT (condition)`
to reverse a comparison, and `AND` or `OR` to join conditions. `AND` binds
more tightly than `OR`. Conditions can be used in `IF`,
`ELSE IF`, and `WHILE`:

```ldpl
IF price * quantity >= 100 AND NOT (SOLD-OUT(item) = 1) THEN
    DISPLAY "bulk order", LF
END IF
```

English forms such as `IS GREATER THAN` work with the comparison syntax
in [control flow](#control-flow-statements). Use symbolic operators when comparing calculated
values or the results of calls.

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
INCREMENT value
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
IN result:name STORE name
IN result:age STORE age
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

## `IN _ STORE _`

The `STORE` statement gives a number or text variable a new value. For
example, `IN greeting STORE "Hello there!"` puts that text in `greeting`.
To assign the result of a calculation, use `SET` as shown in
[expressions](#expressions-and-returning-sub-procedures).

**Syntax:**

```ldpl
IN <variable> STORE <number or text>
```


**Type Conversion Notes:**

If the value to be stored is NUMBER and it's to be stored in a TEXT variable,
the value will be converted to text, so `15` will be turned into `"15"`.
`STORE` can also read a number from text. For example, `IN price STORE "15"`
stores the number `15` if `price` is a NUMBER. The whole text should be a
number, with an optional minus sign and decimal point. If LDPL can't read
it as a number, `STORE` gives you `0`. See [expressions](#expressions-and-returning-sub-procedures)
for which types you can combine in a calculation.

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
PROCEDURE
	IN length GET LENGTH OF names
	IF length IS GREATER THAN 0 AND ( names:0 IS EQUAL TO "Alice" OR names:0 IS EQUAL TO "Bob" ) THEN
		#Code
	END IF
```

The `names` list is empty, so the `length is greater than 0` condition is negative, and the second one is not evaluated \(and the execution continues after the `END IF`\). Thanks to short-circuit evaluation `names:0` is not evaluated and we don\`t get an index out of range runtime error!

## `ELSE IF _ IS _ THEN`

The `ELSE IF` statement is equivalent to writing an `IF` statement inside the `ELSE` statement of another `IF` statement, but shorter. Must be used after an IF statement and before `END IF` or `ELSE`.

**Syntax:**

Use the same kind of condition as in `IF`.

**Example:**

```ldpl
DATA:
	name IS TEXT
PROCEDURE
	IN name STORE "Mike"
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

Use the same kind of condition as in `IF`.

## `FOREVER DO`

Use `FOREVER DO` when the loop should keep going until something inside
it says to stop. `BREAK` leaves the loop.

```ldpl
DATA:
    answer IS TEXT

PROCEDURE
    FOREVER DO
        DISPLAY "Type quit to leave: "
        ACCEPT answer
        IF answer = "quit" THEN
            BREAK
        END IF
    REPEAT
    PRINT "See you next time!"
```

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

`FOR EACH` visits the items of a list in order, starting at index `0`.
Give it a variable of the list's item type. For example, use a `NUMBER MAP`
variable to visit the items in a `LIST OF MAP OF NUMBER`.

For a map, `FOR EACH` visits the **keys** in no particular order. Use a
`TEXT` variable for the key and look up the value with `map:key`.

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
PROCEDURE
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

> [!TIP]
> Label names follow the naming rules stated in the **Identifier Naming Schemes** section of this documentation.


**Example:**

```ldpl
PROCEDURE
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
PROCEDURE
	SUB-PROCEDURE displayNValueTimes
	PARAMETERS:
		value is number
		times is number
	LOCAL DATA:
		i is number
	PROCEDURE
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
	PROCEDURE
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
PROCEDURE
	SUB-PROCEDURE displayTValueTimes
	PARAMETERS:
		value is text
		times is number
	LOCAL DATA:
		i is number
	PROCEDURE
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

> [!TIP]
> This section talks about external sub-procedure calling for **C++ Extensions**. If
> you have not read the section on C++ Extensions yet, ignore this and then come
> back later.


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

# Parallel work

`CALL PARALLEL` starts a sub-procedure on a separate thread. The main program
keeps going. Use a sub-procedure with no parameters. When the main program
exits, LDPL does not wait for background work to finish.

If two threads share a variable, give its lock a name and use the same name
everywhere you read or change the variable. `AWAIT LOCK` waits for the lock.
`UNLOCK` lets another thread take it. Use a single name without spaces.

```ldpl
AWAIT LOCK counter
INCREMENT count
UNLOCK counter
```

Here is a complete example. The background job updates a flag while holding
the lock. The main program checks the flag under the same lock and leaves
the loop once the job is done.

```ldpl
DATA:
    finished IS NUMBER
    finished-here IS NUMBER

PROCEDURE
    CALL PARALLEL BACKGROUND-JOB
    WHILE finished-here = 0 DO
        AWAIT LOCK job-status
        IN finished-here STORE finished
        UNLOCK job-status
        WAIT 10 MILLISECONDS
    REPEAT
    PRINT "All done!"

    SUB BACKGROUND-JOB
        AWAIT LOCK job-status
        IN finished STORE 1
        UNLOCK job-status
    END SUB
```

Keep the locked part short. Release the lock before you return from a
sub-procedure or ask the user to type something.

---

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
relative to the file that imports it. You can also give an absolute path or,
on Unix-like systems, start it with `~/` to look in your home directory.
`IMPORT "greetings.ldpl" AS GREETINGS` is the equivalent file-first form.
Any top-level instructions in the imported file run before the main program's
procedure statements.

The same prefix works for types and ordinary calls. If a module named
`LIBRARY` declares a type `Book`, declare a variable as `book IS LIBRARY:Book`.
`CALL LIBRARY:OPEN WITH book` would call a regular procedure named `OPEN`
in that module.

Import names must be unique within a compilation. `INCLUDE` remains available
for intentional textual inclusion without a namespace.

---

# Input and output

## `DISPLAY`

`DISPLAY` writes values to the screen. Add `LF` to move to a new line.
`CRLF` writes a carriage return followed by a line feed.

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
equivalent to using `DISPLAY` with a line feed at the end. When printing
expressions, separate the values with commas.

**Syntax:**

```ldpl
PRINT <multiple NUMBER, TEXT, TEXT-VAR, NUMBER-VAR or CRLF>
```

**Example:**

```ldpl
PRINT "Hello, " nameVariable "! This is a number -> " 89.1 " :)"
```

## `ACCEPT _`

`ACCEPT` reads one line into a variable. For `TEXT`, you get the line
without its ending line break. A blank line is valid text. For `NUMBER`,
LDPL asks again if the whole line cannot be read as a number.

If the input closes before a usable line arrives, the variable keeps
its previous value. `ACCEPT` sets `ERRORCODE` to `1` and explains what
happened in `ERRORTEXT`. You can use [`TRY`](#safe-error-handling) to handle this,
for example when someone closes the input or a file runs out of lines.
A successful read clears both error variables.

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
IN working-directory EXECUTE AND STORE OUTPUT OF "pwd"
```

Use a declared `TEXT` variable to capture the output. Plain `EXECUTE` runs
the command and discards its standard output. Pass only commands you trust.
The system shell interprets the text.

## `IN _ EXECUTE AND STORE OUTPUT OF _`

This form runs the command and stores its standard output as text.

**Syntax:**

```ldpl
IN <TEXT-VAR> EXECUTE AND STORE OUTPUT OF <TEXT or TEXT-VAR>
```

## `IN _ EXECUTE AND STORE EXIT CODE OF _`

This form runs the command and stores its exit code as a number.

**Syntax:**

```ldpl
IN <NUMBER-VAR> EXECUTE AND STORE EXIT CODE OF <TEXT or TEXT-VAR>
```

## `ACCEPT _ UNTIL EOF`

`ACCEPT UNTIL EOF` reads all the remaining input into a text variable.
It keeps blank lines and the final line break, if there is one. If there
is nothing left to read, you get empty text.

**Syntax:**

```ldpl
ACCEPT <TEXT-VAR> UNTIL EOF
```

## `IN _ LOAD FILE _`


`LOAD FILE` reads a file into a text variable. An empty file is fine. You
get empty text and `ERRORCODE` is `0`. If the file can't be read, the
variable also becomes empty, and `ERRORCODE` tells you what happened.

On Unix-like systems, you can start a path with `~/` to look in your home
directory. A tilde elsewhere in a path is part of the name. These rules
also apply to `WRITE` and `APPEND`.

**Syntax:**

```ldpl
IN <TEXT-VAR> LOAD FILE <TEXT or TEXT-VAR>
```

**Example:**

```ldpl
IN myVariable LOAD FILE "myFolder/myTextFile.txt"
```

**Error Codes:**

If the LOAD operation should fail, the following values will be returned into the `ERRORCODE` and `ERRORTEXT` variables:

* `ERRORCODE`: 1
* `ERRORTEXT`: "The file '&lt;filename&gt;' couldn't be opened."

> [!WARNING]
> Always use the `ERRORCODE` variable to check if the operation was successful or not. Do **not** use `ERRORTEXT` for anything else than displaying the error found, as its contents may change in future releases of LDPL.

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

`ERRORCODE` is `1` if LDPL can't open the file and `2` if writing or
closing it fails. `ERRORTEXT` names the file. Check the error with `TRY`
or try again with a different path. A successful write clears both error
variables.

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

`APPEND` uses the same error codes as `WRITE`.

---

# Text operations

Text in LDPL uses UTF-8. A character and a byte are different things.
For example, `"你好"` has two characters and takes six bytes. If you
read a file with invalid UTF-8, LDPL keeps the original bytes and counts
each invalid byte as one character.

## `IN _ JOIN _`

`IN destination JOIN` puts two or more values together as text. Separate
the values with spaces. Numbers become text, and LDPL only adds spaces
to the result if you include them yourself.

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


## `IN _ REPLACE _ FROM _ WITH _`


`REPLACE` makes a copy of the original text with each match replaced. It
works from left to right, so matches cannot overlap. If the text to find
is empty, you get the original text back. To remove a piece of text, use
an empty replacement instead.

**Syntax:**

```ldpl
IN <destination> REPLACE <old> FROM <original> WITH <new>
```

**Example:**

```ldpl
IN sentiment REPLACE "COBOL" FROM "COBOL is great!" WITH "LDPL"
DISPLAY sentiment crlf
```

Outputs:

```text
LDPL is great!
```

## `IN _ SPLIT _ BY _`


The `SPLIT` statement breaks up a single TEXT variable into multiple parts based on another TEXT variable and puts those parts into sub-indexes of a `TEXT LIST`, starting at the NUMBER `0` and incrementing by whole numbers. This allows you to break up a text sentence into multiple parts by splitting on spaces, for example. Or to split a file into lines by splitting on `"\n"`

To break TEXT into individual characters, split by the empty string of `""`.

**Syntax:**

```ldpl
IN <TEXT-LIST> SPLIT <TEXT-VAR or TEXT> BY <TEXT-VAR or TEXT>
```

**Example:**

```ldpl
DATA:
	parts IS TEXT LIST
PROCEDURE
	IN parts SPLIT "Hello there!" BY " "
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
PROCEDURE
	IN parts SPLIT "onomatopoeia" BY ""
	DISPLAY parts:3 " is M " crlf
```

will output:

```text
m is M
```

## `IN _ GET CHARACTER AT _ FROM _`

`GET CHARACTER AT` copies one character into a text variable. Positions
start at `0`. A positive position with a decimal part is rounded down.

If the position is negative or there is no character there, the result
is empty text and `ERRORCODE` is `1`. You can catch this with
[`TRY`](#safe-error-handling). A successful lookup clears `ERRORCODE`
and `ERRORTEXT`.

**Syntax:**

```ldpl
IN <TEXT-VAR> GET CHARACTER AT <NUMBER-VAR or NUMBER> FROM <TEXT-VAR or TEXT>
```

## `IN _ GET LENGTH OF _`

The `GET LENGTH OF` statement counts the number of characters in the passed TEXT and stores that number in the NUMBER variable.

**Syntax:**

```ldpl
IN <NUMBER-VAR> GET LENGTH OF <TEXT-VAR or TEXT>
```

## `IN _ GET BYTE COUNT OF _`

The `GET BYTE COUNT OF` statement counts the bytes in the passed TEXT and stores that number in the NUMBER variable.

**Syntax:**

```ldpl
IN <NUMBER-VAR> GET BYTE COUNT OF <TEXT-VAR or TEXT>
```

## `IN _ GET ASCII CHARACTER _`

The `GET ASCII CHARACTER` statement stores the character with the ASCII code passed in NUMBER or NUMBER-VAR in TEXT-VAR.

**Syntax:**

```ldpl
IN <TEXT-VAR> GET ASCII CHARACTER <NUMBER or NUMBER-VAR>
```

## `IN _ GET CHARACTER CODE OF _`

The `GET CHARACTER CODE OF` statement stores the ASCII code of the character passed in TEXT or TEXT-VAR in NUMBER-VAR. Will fail if the length of the string passed in TEXT or TEXT-VAR is not 1.

**Syntax:**

```ldpl
IN <NUMBER-VAR> GET CHARACTER CODE OF <TEXT or TEXT-VAR>
```

**Error Codes:**

Multi-byte characters \(like emojis and non-ASCII characters\) cannot be parsed by this statement. When trying to do so, the operation will fail and the following values will be returned into the `ERRORCODE` and `ERRORTEXT` variables:

* `ERRORCODE`: 1
* `ERRORTEXT`: "Multibyte character received \(probably UTF-8\). Can't be parsed into a single number."

> [!WARNING]
> Always use the `ERRORCODE` variable to check if the operation was successful or not. Do **not** use `ERRORTEXT` for anything else than displaying the error found, as its contents may change in future releases of LDPL.


## `IN _ STORE QUOTE`

Use `IN destination STORE QUOTE` to put several lines in a single text
variable. Finish the block with `END QUOTE` on its own line. You can type
double quotes directly inside the block, and LDPL keeps spaces and tabs
as you typed them. Line breaks between lines become `LF`. The ending
line break is dropped. Use `IN destination STORE TRIMMED QUOTE` to trim
the edges of each line.

**Syntax:**

```ldpl
IN <TEXT-VAR> STORE QUOTE
	#Text goes here
END QUOTE
```

**Example:**

```ldpl
DATA:
template IS TEXT

PROCEDURE
IN template STORE QUOTE
<html>
	<head><title>{{title}}</title></head>
	<body>{{body}}</body>
</html>
END QUOTE

PRINT template
```

## `IN _ GET INDEX OF _ FROM _`


`GET INDEX OF` finds where a piece of text first appears. It counts
characters starting at `0`. If the text is missing, the result is `-1`.
Searching for empty text gives `0`.

**Syntax:**

```ldpl
IN <NUMBER-VAR> GET INDEX OF <TEXT or TEXT-VAR> FROM <TEXT or TEXT-VAR>
```

**Example:**

```ldpl
DATA:
	position IS NUMBER
PROCEDURE
	IN position GET INDEX OF "is" FROM "LDPL is nice!"
	DISPLAY position CRLF
	# Will display 5.
```

## `IN _ COUNT _ FROM _`

`COUNT` counts how many times one piece of text appears in another.
Matches can overlap. For example, `"ana"` appears twice in `"banana"`.
Empty text matches at every character boundary, including the end.

**Syntax:**

```ldpl
IN <NUMBER-VAR> COUNT <TEXT or TEXT-VAR> FROM <TEXT or TEXT-VAR>
```

**Example:**

```ldpl
DATA:
	count IS NUMBER
PROCEDURE
	IN count COUNT "the" FROM "the cat is called theodore"
	DISPLAY count CRLF
	# Will display 2, as the can be found two times in that sentence.
```

## `IN _ SUBSTRING _ FROM _ LENGTH _`

`SUBSTRING` copies a piece of text starting at a position you choose.
Positions start at `0`. Use `LENGTH` to say how many characters to copy.
If you start at or beyond the end, you get empty text. If the requested
length goes past the end, you get the characters that are left. A negative
position starts at `0`, and a length of zero or less gives empty text.

**Syntax:**

```ldpl
IN <TEXT-VAR> SUBSTRING <TEXT or TEXT-VAR> FROM <NUMBER or NUMBER-VAR> LENGTH <NUMBER or NUMBER-VAR>
```

**Example:**

```ldpl
DATA:
	foo IS TEXT
PROCEDURE
	IN foo SUBSTRING "Hello there!" FROM 1 LENGTH 4
	# This will extract 4 characters from position 1
	DISPLAY foo CRLF
	# Will display "ello"
```

## `IN _ TRIM _`


`TRIM` removes ASCII whitespace, such as spaces, tabs, and line breaks,
from both ends of a piece of text. It keeps the whitespace between words.

**Syntax:**

```ldpl
IN <TEXT-VAR> TRIM <TEXT or TEXT-VAR>
```

**Example:**

```ldpl
DATA:
	foo IS TEXT
PROCEDURE
	IN foo TRIM "    hello there!         "
	DISPLAY foo CRLF
	# Will display "hello there!"
```

## `IN _ CONVERT _ TO UPPERCASE`

`CONVERT` changes ASCII letters to uppercase and stores the result in a
TEXT variable. Letters such as `é` stay as you wrote them.

**Syntax:**

```ldpl
IN <TEXT-VAR> CONVERT <TEXT or TEXT-VAR> TO UPPERCASE
```

**Example:**

```ldpl
DATA:
	greeting IS TEXT
PROCEDURE
	IN greeting CONVERT "hello there!" TO UPPERCASE
	DISPLAY greeting CRLF
	# Will display "HELLO THERE!"
```

## `IN _ CONVERT _ TO LOWERCASE`

`CONVERT` changes ASCII letters to lowercase and stores the result in a
TEXT variable. Letters such as `É` stay as you wrote them.

**Syntax:**

```ldpl
IN <TEXT-VAR> CONVERT <TEXT or TEXT-VAR> TO LOWERCASE
```

**Example:**

```ldpl
DATA:
	greeting IS TEXT
PROCEDURE
	IN greeting CONVERT "HELLO THERE!" TO LOWERCASE
	DISPLAY greeting CRLF
	# Will display "hello there!"
```

---

# Arithmetic

> [!NOTE]
> For new code, `SET destination TO <expression>` supports typed, composable
> expressions and returning procedure calls. See
> [Expressions and returning sub-procedures](#expressions-and-returning-sub-procedures). `IN ... SOLVE`
> remains available for compatibility and simple numeric calculations.

When a statement puts its answer in another variable, write that
variable first. Read `IN total ADD price AND tax` as “put the sum of price
and tax in total.”

## `IN _ SOLVE _`

`IN ... SOLVE` evaluates an arithmetic expression and puts the answer in a
number variable. Use it with numbers and the operators `+`, `-`, `/`, and
`*`. In new code, `SET` also lets you use calls and modulo in a calculation.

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

PROCEDURE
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

## `IN _ FLOOR _`

The `IN destination FLOOR value` statement rounds the value down to an integer
and stores the result in a NUMBER variable.

**Syntax:**

```ldpl
IN <NUMBER-VAR> FLOOR <NUMBER-VAR>
```

## `IN _ CEIL _`

The `IN destination CEIL value` statement rounds the value up to an integer
and stores the result in a NUMBER variable.

**Syntax:**

```ldpl
IN <NUMBER-VAR> CEIL <NUMBER-VAR>
```

## `IN _ ADD _ AND _`

The `ADD` statement adds two NUMBER values and stores the result in a NUMBER variable.

**Syntax:**

```ldpl
 IN <NUMBER-VAR> ADD <NUMBER-VAR or NUMBER> AND <NUMBER-VAR or NUMBER>
```

## `IN _ SUBTRACT _ FROM _`

The `SUBTRACT` statement subtracts two NUMBER values and stores the result in a NUMBER variable.

**Syntax:**

```ldpl
 IN <NUMBER-VAR> SUBTRACT <NUMBER-VAR or NUMBER> FROM <NUMBER-VAR or NUMBER>
```

## `IN _ MULTIPLY _ BY _`

The `MULTIPLY` statement multiplies two NUMBER values and stores the result in a NUMBER variable.

**Syntax:**

```ldpl
 IN <NUMBER-VAR> MULTIPLY <NUMBER-VAR or NUMBER> BY <NUMBER-VAR or NUMBER>
```


## `IN _ DIVIDE _ BY _`

The `DIVIDE` statement divides two NUMBER values and stores the result in a NUMBER variable.

**Syntax:**

```ldpl
 IN <NUMBER-VAR> DIVIDE <NUMBER-VAR or NUMBER> BY <NUMBER-VAR or NUMBER>
```

## `IN _ MODULO _ BY _`

The `MODULO` statement calculates the remainder of the modulo operation between two NUMBER values and stores the result in a NUMBER variable.

**Syntax:**

```ldpl
 IN <NUMBER-VAR> MODULO <NUMBER-VAR or NUMBER> BY <NUMBER-VAR or NUMBER>
```


## `IN _ GET RANDOM`

The `GET RANDOM` statement stores a random value between 0 \(inclusive\) and 1 \(noninclusive\) in a NUMBER variable.

**Syntax:**

```ldpl
IN <NUMBER-VAR> GET RANDOM
```

## `IN _ RAISE _ TO _`

`IN result RAISE base TO exponent` raises the base to the given power.

**Syntax:**

```ldpl
IN <NUMBER-VAR> RAISE <NUMBER-VAR or NUMBER> TO <NUMBER-VAR or NUMBER>
```

## `IN _ LOG _`

`LOG` calculates the natural logarithm of a number.

**Syntax:**

```ldpl
IN <NUMBER-VAR> LOG <NUMBER-VAR or NUMBER>
```

## `IN _ SIN _`

`SIN` calculates the sine of an angle in radians.

**Syntax:**

```ldpl
IN <NUMBER-VAR> SIN <NUMBER-VAR or NUMBER>
```

## `IN _ COS _`

`COS` calculates the cosine of an angle in radians.

**Syntax:**

```ldpl
IN <NUMBER-VAR> COS <NUMBER-VAR or NUMBER>
```

## `IN _ TAN _`

`TAN` calculates the tangent of an angle in radians.

**Syntax:**

```ldpl
IN <NUMBER-VAR> TAN <NUMBER-VAR or NUMBER>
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

Lists keep items in order. Start with `PUSH` to add something, then use
`list:0` to read the first item.

## `IN _ FIND _ IN _`

`FIND` stores the zero-based position of the first matching value, or `-1` if
the value is absent. The value must have exactly the list's element type.

```ldpl
IN position FIND "cat" IN animals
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
PUSH <value> TO <list>
PUSH LIST TO <list of lists>
PUSH MAP TO <list of maps>
```

**Example:**

```ldpl
DATA:
	foo IS TEXT LIST
PROCEDURE
	PUSH "First index" TO foo
	PUSH "Second index" TO foo
```

In the above example, `foo` now contains the value `"First index"` at index `0` and the value `"Second index"` at index `1`.
The value must match the list's item type. Use `PUSH LIST` or `PUSH MAP`
to add an empty list or map.

## `CLEAR`

The `CLEAR` statement empties a LIST, thus deleting all its contents. The LIST itself is not deleted though, and can still be used and filled with new elements after a `CLEAR` statement has been executed.

**Syntax:**

```ldpl
CLEAR <LIST>
```

## `IN _ COPY _`

`IN destination COPY source` replaces the destination list with a copy
of the source. Both lists must have the same type. Each item keeps its
place in the copy.

**Syntax:**

```ldpl
IN <TEXT-LIST> COPY <TEXT-LIST>
IN <NUMBER-LIST> COPY <NUMBER-LIST>
```

**Example:**

```ldpl
DATA:
	foo IS TEXT LIST
	bar IS TEXT LIST
PROCEDURE
	PUSH "Hello there!" TO foo
	PUSH "How are you?" TO foo
	IN bar COPY foo
	DISPLAY bar:0 " " bar:1 CRLF
	# Will display "Hello there! How are you?"
```

## `IN _ GET LENGTH OF _`

`GET LENGTH OF` stores the number of items in a list.

**Syntax:**

```ldpl
IN <NUMBER-VAR> GET LENGTH OF <LIST>
```

**Example:**

```ldpl
DATA:
	foo IS TEXT LIST
	count IS NUMBER
PROCEDURE
	PUSH "Hello there!" TO foo
	PUSH "How are you?" TO foo
	IN count GET LENGTH OF foo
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

`REMOVE ELEMENT AT` removes an item from a list by its position. The
first item is at `0`. A positive position with a decimal part is rounded
down. If the position is negative or past the last item, the list stays
as it is.

**Syntax:**

```ldpl
REMOVE ELEMENT AT <NUMBER-VAR or NUMBER> FROM <LIST>
```

**Example:**

```ldpl
DATA:
	foo IS TEXT LIST
PROCEDURE
	PUSH "Hello there!" TO foo
	PUSH "How are you?" TO foo
	REMOVE ELEMENT AT 0 FROM foo
	DISPLAY foo:0 CRLF
	# Will display "How are you?"
```

---

# Maps

Use a map when you want to look up something by a key, such as a name.
Try `IF "cat" IN animals THEN` to check for a key without adding it.

## `CLEAR`

The `CLEAR` statement empties a MAP, thus deleting all its contents. The MAP itself is not deleted though, and can still be used and filled with new elements after a `CLEAR` statement has been executed.

**Syntax:**

```ldpl
CLEAR <MAP>
```

## `IN _ COPY _`

`IN destination COPY source` replaces the destination map with a copy
of the source. Both maps must have the same type. The copy keeps each
key and its value.

**Syntax:**

```ldpl
IN <TEXT-MAP> COPY <TEXT-MAP>
IN <NUMBER-MAP> COPY <NUMBER-MAP>
```

**Example:**

```ldpl
DATA:
	foo IS TEXT MAP
	bar IS TEXT MAP
PROCEDURE
	IN foo:0 STORE "Hello there!"
	IN foo:7 STORE "How are you?"
	IN bar COPY foo
	DISPLAY bar:0 " " bar:7 CRLF
	# Will display "Hello there! How are you?"
```


## `IN _ GET KEY COUNT OF _`

`GET KEY COUNT OF` stores the number of keys in a map.

**Syntax:**

```ldpl
IN <NUMBER-VAR> GET KEY COUNT OF <MAP>
```

**Example:**

```ldpl
DATA:
	foo IS TEXT MAP
	count IS NUMBER
PROCEDURE
	IN foo:0 STORE "Hello there!"
	IN foo:7 STORE "How are you?"
	IN count GET KEY COUNT OF foo
	DISPLAY count CRLF
	# Will display 2
```


## `IN _ GET KEYS OF _`

`GET KEYS OF` replaces the destination list with the map's keys as text.
Their order can vary. Run `SORT` on the list if you want alphabetical order.

**Syntax:**

```ldpl
IN <TEXT-LIST> GET KEYS OF <MAP>
```

**Example:**

```ldpl
DATA:
	foo IS TEXT MAP
	bar IS TEXT LIST
PROCEDURE
	IN foo:0 STORE "Hello there!"
	IN foo:7 STORE "How are you?"
	IN foo:"cat" STORE "I like cats"
	IN foo:"dog" STORE "I love dogs"
	IN foo:3 STORE "LDPL is nice"
	IN bar GET KEYS OF foo
```

At the end of the execution of the previous excerpt of code, the `TEXT LIST` called `bar` will contain the values `"0"`, `"7"`, `"cat"`, `"dog"` and `"3"` at indexes that are consecutive integers starting at zero.

---

# Time

## `WAIT _ MILLISECONDS` / `WAIT _` /  `SLEEP _`

`WAIT` pauses the current thread. A thousand milliseconds is one second,
so `WAIT 1000 MILLISECONDS` gives your program a moment to catch its breath.

**Syntax:**

```ldpl
WAIT <NUMBER or NUMBER-VAR> MILLISECONDS
# or
WAIT <NUMBER or NUMBER-VAR>
# or
SLEEP <NUMBER or NUMBER-VAR>
```

## `IN _ GET YEAR`

`GET YEAR` stores the year according to the system's local clock.
The month, day, hour, minutes, and seconds also use local time.

**Syntax:**

```ldpl
IN <number-var> GET YEAR
```

## `IN _ GET MONTH`

`GET MONTH` stores the month as a number from 1 to 12.

**Syntax:**

```ldpl
IN <number-var> GET MONTH
```

## `IN _ GET DAY`

`GET DAY` stores the day of the month as a number from 1 to 31.

**Syntax:**

```ldpl
IN <number-var> GET DAY
```

## `IN _ GET HOUR`

`GET HOUR` stores the hour on a 24-hour clock.

**Syntax:**

```ldpl
IN <number-var> GET HOUR
```

## `IN _ GET MINUTES`

`GET MINUTES` stores the current minute.

**Syntax:**

```ldpl
IN <number-var> GET MINUTES
```

## `IN _ GET SECONDS`

`GET SECONDS` stores the current second.

**Syntax:**

```ldpl
IN <number-var> GET SECONDS
```

## `IN _ GET EPOCH`

`GET EPOCH` stores the current Unix time (the number of seconds that
have elapsed since the Unix epoch, that is the time 00:00:00 UTC on 1 January
1970) in the passed number variable.

**Syntax:**

```ldpl
IN <number-var> GET EPOCH
```

## `IN _ GET ELAPSED MILLISECONDS`

`GET ELAPSED MILLISECONDS` tells you how many milliseconds have passed
since your program started.

**Syntax:**

```ldpl
IN <number-var> GET ELAPSED MILLISECONDS
```

---

# Safe Error Handling

`TRY`, `ON ERROR`, and `END TRY` provide structured handling for LDPL
operations that report failures through `ERRORCODE` and `ERRORTEXT`.

Save this as `read-notes.ldpl`:

```ldpl
DATA:
    contents IS TEXT

PROCEDURE
    TRY
        IN contents LOAD FILE "notes.txt"
        DISPLAY contents
    ON ERROR
        PRINT "Could not read your notes. " errortext
    END TRY
```

Build it and run the resulting `./read-notes-bin`. Try it once without
`notes.txt`, then create that file with a short line of text and run it again.

Entering `TRY` clears the previous error. If an operation in its body sets
`ERRORCODE` to a nonzero value, execution moves to `ON ERROR`. There you can
look at `ERRORCODE` and `ERRORTEXT`. Reaching `END TRY` normally clears both.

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
        IN contents LOAD FILE filename
    ON ERROR
        DISPLAY "Adding context before re-raising." LF
        RAISE ERROR
    END TRY
ON ERROR
    DISPLAY "Final handler: " errortext LF
END TRY
```

`TRY` handles failures reported through the LDPL error variables and errors
raised explicitly by LDPL. An out-of-range list access still stops the program.
Exceptions thrown directly by C++ extensions fall outside this mechanism.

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

Declare a C++ variable again in your LDPL data section with the matching
type and the `EXTERNAL` keyword. That lets the two files share the variable.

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

Extensions can create variables and functions accessible through
`CALL EXTERNAL` and `IS EXTERNAL`. Include a C++11 source file with
`EXTENSION "file.cpp"`. To link a library, pass a link option with `FLAG`,
for example `FLAG "-lSDL2"`.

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
#include <iostream>

void PROMPT_ADD()
{
    int first, second;
    std::cout << "First number? ";
    if (!(std::cin >> first)) return;
    std::cout << "Second number? ";
    if (!(std::cin >> second)) return;
    std::cout << "Sum: " << first + second << '\n';
}
```

can be accessed from LDPL in the following way

```ldpl
extension "add.cpp"

PROCEDURE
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

 * `ldpl_number` is the runtime's `LdplNumber` type, which can hold a large
   integer or a double-precision floating-point value.
 * The `ldpl_text` data type is a special UTF-8 string class used just like the regular C++ `std::string` class, with the exception that if you want to get an `std::string` from an `ldpl_text` you can call the `ldpl_text` method `ldpl_text::str_rep()` to get the `std::string` representation of an `ldpl_text`. Just like you would use `std::string::c_str()` to get the C `char*` representation of an `std::string`.
 * The `ldpl_list<T>` data type represents an `std::vector` with a special `[]` operator overload.
 * The `ldpl_map<T>` data type represents an `std::unordered_map` with special `[]` operator overloadings.

You can read the type definitions in [ldpl_lib.cpp](src/ldpl_lib/ldpl_lib.cpp).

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

PROCEDURE
    in a store 100
    in b store 250
    call external add
    display sum lf
```

Building and running this program will print `350`.

## Building C++ Extensions

Keep your `.cpp` file next to the LDPL source and use `EXTENSION` to include
it. Paths are relative to the LDPL file that declares the extension.

If your C++ extension files require extra flags to be passed to the C++ compiler in order to compile \(for example, `-lSDL` when working with SDL\) you can use the `flag` statement (explained in detail in the **Code Structure** section of this documentation) to pass flags to the C++ compiler.

```ldpl
extension "otherFile.cpp"
flag "-lSDL2"
data:
    #...
PROCEDURE
    #...
```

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

PROCEDURE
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
external sub-procedure helloWorld
    #...
end sub-procedure
```

or just

```ldpl
external sub helloWorld
    #...
end sub
```

To invoke one from LDPL, use `CALL EXTERNAL helloWorld`. Use the same external
naming rules for both C++ functions and LDPL sub-procedures marked `EXTERNAL`.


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
