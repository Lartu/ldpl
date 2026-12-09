Use a map when you want to look up something by a key, such as a name.
Try `IF "cat" IN animals THEN` to check for a key without adding it.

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
PROCEDURE
	STORE "Hello there!" IN foo:0
	STORE "How are you?" IN foo:7
	COPY foo TO bar
	DISPLAY bar:0 " " bar:7 CRLF
	# Will display "Hello there! How are you?"
```


## `IN _ GET KEY COUNT OF _`

The `GET KEY COUNT OF - IN` statement stores the amount of elements \(or, analogously, keys\) stored in a MAP into a numeric variable.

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
	STORE "Hello there!" IN foo:0
	STORE "How are you?" IN foo:7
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
	STORE "Hello there!" IN foo:0
	STORE "How are you?" IN foo:7
	STORE "I like cats" IN foo:"cat"
	STORE "I love dogs" IN foo:"dog"
	STORE "LDPL is nice" IN foo:3
	IN bar GET KEYS OF foo
```

At the end of the execution of the previous excerpt of code, the `TEXT LIST` called `bar` will contain the values `"0"`, `"7"`, `"cat"`, `"dog"` and `"3"` at indexes that are consecutive integers starting at zero.
