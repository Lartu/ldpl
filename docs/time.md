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

The `get month in _` stores the current month number (1 - 12) in the passed number variable.

**Syntax:**

```ldpl
IN <number-var> GET MONTH
```

## `IN _ GET DAY`

The `get day in _` stores the current day of the month (1 - 31) in the passed number variable.

**Syntax:**

```ldpl
IN <number-var> GET DAY
```

## `IN _ GET HOUR`

The `get hour in _` stores the current hour in the passed number variable.

**Syntax:**

```ldpl
IN <number-var> GET HOUR
```

## `IN _ GET MINUTES`

The `get minutes in _` stores the current minutes in the passed number variable.

**Syntax:**

```ldpl
IN <number-var> GET MINUTES
```

## `IN _ GET SECONDS`

The `get seconds in _` stores the current seconds in the passed number variable.

**Syntax:**

```ldpl
IN <number-var> GET SECONDS
```

## `IN _ GET EPOCH`

The `get epoch in _` stores the current Unix time (the number of seconds that
have elapsed since the Unix epoch, that is the time 00:00:00 UTC on 1 January
1970) in the passed number variable.

**Syntax:**

```ldpl
IN <number-var> GET EPOCH
```

## `IN _ GET ELAPSED MILLISECONDS`

The `get elapsed milliseconds in _` stores the number of elapsed milliseconds since the program start in the passed number variable.

**Syntax:**

```ldpl
IN <number-var> GET ELAPSED MILLISECONDS
```
