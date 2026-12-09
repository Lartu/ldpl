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
