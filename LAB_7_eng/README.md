# Lab 7 — Two-dimensional arrays (matrices), variant 6

Author: Maksim Shmakov, Taras Shevchenko National University of Kyiv, Dept. of PST

## Task 1 (`Task_1.cpp`) — Basic operations on two-dimensional arrays

Create a square matrix whose dimension `n >= 3` is entered from the keyboard. Provide a menu for choosing
how to create the matrix: keyboard input or generation of pseudo-random positive and negative numbers.

- Find the maximum and minimum elements of the matrix and their indices.
- Swap the rows that contain the maximum and minimum elements.
- If the maximum and minimum elements are in the same column, find the sum of the elements of this column;
  otherwise find the sum of the elements located above the main diagonal.
- Print the input matrix as a table, the maximum and minimum elements and their indices,
  the matrix after swapping the rows, and the sums found.

Restrictions: using STL, vectors, pointers, dynamic arrays, `new`, `delete` is forbidden.

## Task 2 (`Task_2.cpp`) — Matrix algebra algorithms

Find the sum and the difference of two matrices `A`, `B` of the same dimension and check the matrices for equality.
The dimensions of `A` and `B` are entered from the keyboard.

- Check whether addition and subtraction can be performed; if the dimensions differ, print a message.
- Use a menu to choose how to create the matrices: keyboard input of the element values or generation of
  pseudo-random numbers in a range entered from the keyboard.
- Print the input matrices and the results of the sum, difference and equality check.

Restrictions: using STL, vectors, pointers, dynamic arrays, `new`, `delete` is forbidden.
