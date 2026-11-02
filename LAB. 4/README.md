# Lab 4 — Loops: series expansion and continued fractions

Author: Maksim Shmakov, Taras Shevchenko National University of Kyiv, Dept. of PST

## Exercise 1 (`Exercise1.cpp`) — Taylor series

Compute and tabulate the function

```
    / cos^2(x) * cos(x^2),     if -1 <= x <= 1
y = |
    \ cos(x/2) / cos(x + 0.5), if 1 < x <= 2
```

for `x` in the range from -2 to 3 with step 0.5 (outside the defined ranges the function is not defined).

Use the Taylor series expansion of cosine:

```
cos(x) = 1 - x^2/2! + x^4/4! - x^6/6! + ...
```

The calculation accuracy `t` is entered from the keyboard (e.g. 10^-5). For every `x` print the value computed
with the series, the value computed with the standard `cos()` function, and the error.

## Exercise 2 (`Exercise2.cpp`) — Continued fraction

Compute the infinite continued fraction that expresses the number `sqrt(3)`:

```
sqrt(3) = 1 + 1/(1 + 1/(2 + 1/(1 + 1/(2 + ...))))
```

Coefficients: `a0 = 1`, then `1, 2, 1, 2, ...`. The accuracy `t` is entered from the keyboard (e.g. 10^-5).
Print every approximation, the standard `sqrt(3)` value and the error; stop when `|y(n) - y(n-1)| < t`.
