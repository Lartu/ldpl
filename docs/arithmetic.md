> [!NOTE]
> For new code, `SET destination TO <expression>` supports typed, composable
> expressions and returning procedure calls. See
> [Expressions and returning sub-procedures](expressions.md). `IN ... SOLVE`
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
