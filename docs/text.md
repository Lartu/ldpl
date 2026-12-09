Text in LDPL uses UTF-8. A character and a byte are different things.
For example, `"你好"` has two characters and takes six bytes.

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


## `IN _ REPLACE _ FROM _ WITH _`


The `REPLACE` statement finds and replaces every occurrence of a value with another within a third value. The result is then stored in a TEXT variable.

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

The `GET CHARACTER AT` statement gets the character at the position indicated by the NUMBER value from the TEXT value and stores it in a TEXT variable.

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
double quotes directly inside the block. The ending line break is dropped.
Use `IN destination STORE TRIMMED QUOTE` to trim the edges of each line.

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


The `GET INDEX OF - FROM - IN` statement stores in a NUMBER variable the position of the first occurrence of a specified value in a string or TEXT variable. The first position of a string \(the first letter\) is considered to be the position number `0`. The value `-1` is stored if there are no occurrences.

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

The `COUNT - FROM - IN` statement counts all the appearances of a string in another string and stores that value in a NUMBER variable.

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

The `SUBSTRING - FROM - LENGTH - IN` statement extracts parts of a string, beginning at the character at the specified position and storing in the destination TEXT variable the specified number of characters.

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


The `TRIM - IN` statement removes whitespace from both sides of a string and stores the resulting string in a TEXT variable.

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
TEXT variable.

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
TEXT variable.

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
