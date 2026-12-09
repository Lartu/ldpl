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
