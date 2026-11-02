# Lab 5 — Recursion (variant 10)

Author: Maksim Shmakov, Taras Shevchenko National University of Kyiv, Dept. of PST

## Exercise 1 (`Exercise_1.cpp`) — Pascal's triangle

```
            / 1,                          if j = 0 or j = i
  f(i, j) = |
            \ f(i-1, j-1) + f(i-1, j),    otherwise
```

Print the first `n` rows of Pascal's triangle using the recursive definition of its elements.
Implement both a **recursive** and an **iterative** solution and compare their efficiency:
maximum recursion depth, number of recursive calls and number of loop iterations.

## Exercise 2 (`Exercise_2.cpp`) — Sequences of zeros and ones

Enter two natural numbers `a` and `b` from the keyboard. Determine the number of sequences consisting of
`a` zeros and `b` ones in which no two zeros are adjacent. Print the sequences found.

Restrictions: using recursion is mandatory; arrays and strings are forbidden.
