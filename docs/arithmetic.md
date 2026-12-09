> [!NOTE]
> For new code, `SET destination TO <expression>` supports typed, composable
> expressions and returning procedure calls. See
> [Expressions and returning sub-procedures](expressions.md). `IN ... SOLVE`
> remains available for compatibility and simple numeric calculations.

When a statement puts its answer in another variable, you can put that
variable first. Read `IN total ADD price AND tax` as “put the sum of price
and tax in total.” The older `ADD price AND tax IN total` also works.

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

The `FLOOR _ IN _` statement rounds down the value of NUMBER-VAR to the nearest lower integer
and stores the result in a NUMBER variable.

**Syntax:**

```ldpl
IN <NUMBER-VAR> FLOOR <NUMBER-VAR>
```

## `IN _ CEIL _`

The `CEIL _ IN _` statement rounds up the value of NUMBER-VAR to the nearest higher integer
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

The `RAISE <a> TO <b> IN <c>` statement calculates `a^b` and stores the result in `c`.

**Syntax:**

```ldpl
IN <NUMBER-VAR> RAISE <NUMBER-VAR or NUMBER> TO <NUMBER-VAR or NUMBER>
```

## `IN _ LOG _`

The `LOG _ IN _` statement calculates the natural logarithm of a NUMBER and stores the result in a NUMBER variable.

**Syntax:**

```ldpl
IN <NUMBER-VAR> LOG <NUMBER-VAR or NUMBER>
```

## `IN _ SIN _`

The `SIN _ IN _` statement calculates the sine of a NUMBER and stores the result in a NUMBER variable.

**Syntax:**

```ldpl
IN <NUMBER-VAR> SIN <NUMBER-VAR or NUMBER>
```

## `IN _ COS _`

The `COS _ IN _` statement calculates the cosine of a NUMBER and stores the result in a NUMBER variable.

**Syntax:**

```ldpl
IN <NUMBER-VAR> COS <NUMBER-VAR or NUMBER>
```

## `IN _ TAN _`

The `TAN _ IN _` statement calculates the tangent of a NUMBER and stores the result in a NUMBER variable.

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
