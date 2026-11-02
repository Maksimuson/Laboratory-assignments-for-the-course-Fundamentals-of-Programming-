# Lab 8 — Variant 6 (pointers, sparse matrices)

Student: Shmakov Maksym, group IPZ-13

## Task 6* — Sparse matrix in CRS format
Work with a sparse matrix stored in the **CRS (Compressed Row Storage)** format, which consists of three arrays:

- `AN` — values of the non-zero elements;
- `JA` — column numbers of the non-zero elements;
- `IA` — indices of the beginning of each row in `AN` (rows + 1 elements).

Implement a menu with the following items:

1. Generate a sparse matrix (even number of rows, more than 60% of the elements are zeros) in CRS format.
2. Print the matrix.
3. Print the arrays `AN`, `JA`, `IA`.
4. Calculate the scalar products of the i-th and (i+1)-th rows (sparse-matrix algorithm).
5. Calculate the same scalar products using the standard algorithm.
6. Compare the execution time and the memory used by both algorithms.

Restrictions:

- The use of STL is forbidden.
- The menu must be implemented with pointers to functions.
- Memory must be allocated dynamically, and access to the elements must be done through pointers.
