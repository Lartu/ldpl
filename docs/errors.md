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
