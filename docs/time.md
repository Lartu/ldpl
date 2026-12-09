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
