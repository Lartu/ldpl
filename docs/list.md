Lists keep items in order. Start with `PUSH` to add something, then use
`list:0` to read the first item.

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
PROCEDURE
	PUSH "Hello there!" TO foo
	PUSH "How are you?" TO foo
	COPY foo TO bar
	DISPLAY bar:0 " " bar:1 CRLF
	# Will display "Hello there! How are you?"
```

## `IN _ GET LENGTH OF _`

The `GET LENGTH OF - IN` statement stores the amount of elements stored in a LIST \(or, analogously, the length of the LIST\) into a numeric variable.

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

The `REMOVE ELEMENT AT - FROM` statement deletes the element at the specified index from a LIST. If the index is out of bounds, this statement does nothing.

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
