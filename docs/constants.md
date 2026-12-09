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
[returning sub-procedure](expressions.md) can receive a constant by value.
A parameter explicitly declared `REFERENCE` needs a writable variable.
