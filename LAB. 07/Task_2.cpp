//  Task 7.2. Matrix algebra algorithms
//  Find the sum and the difference of two matrices A, B of the same dimension.
//  Check the matrices for equality. The dimensions of matrices A, B are entered from the keyboard.
//  Check whether matrix addition and subtraction can be performed.
//  If the dimensions of the matrices differ, print the corresponding message.
//  Use a menu to choose how to create the matrices: keyboard input of the element values
//  or generation of pseudo-random numbers in a range of values entered from the keyboard.
//  Print the input matrices and the results of their sum, difference and the equality check.
//  Using STL, vectors, pointers, dynamic arrays, new, delete is forbidden.

#include <iostream> // stream input/output library
#include <iomanip>  // setw
#include <cstdlib>  // rand, srand, system
#include <ctime>    // time
#include <windows.h>
using namespace std;

const int MAXN = 10;      // maximum allowed number of rows and columns
int rowsA, colsA;         // dimensions of matrix A
int rowsB, colsB;         // dimensions of matrix B
int choose;               // way of creating the matrices
int lo, hi;               // range for generating pseudo-random numbers
int A[MAXN][MAXN];        // matrix A
int B[MAXN][MAXN];        // matrix B
int S[MAXN][MAXN];        // sum of the matrices
int D[MAXN][MAXN];        // difference of the matrices
bool equalAB;             // result of the equality check

/// <summary>
/// Author identification and problem statement
/// </summary>
void identification()
{
    cout << "lab7 var 6 task 2: Author Maksim Shmakov, Taras Shevchenko National University of Kyiv, Dept. of PST" << endl;
    cout << "Create two matrices A and B (keyboard input or generation)." << endl
        << "Find their sum and difference if the dimensions are the same." << endl
        << "Check the matrices for equality." << endl << endl;
}

/// <summary>
/// Input of the matrix dimensions
/// </summary>
/// <param name="name">matrix name</param>
/// <param name="r">number of rows</param>
/// <param name="c">number of columns</param>
void inputSize(char name, int& r, int& c)
{
    do
    {
        cout << "Matrix " << name << ": enter the number of rows (from 1 to " << MAXN << "):" << endl;
        cin >> r;
    } while (r < 1 || r > MAXN);
    do
    {
        cout << "Matrix " << name << ": enter the number of columns (from 1 to " << MAXN << "):" << endl;
        cin >> c;
    } while (c < 1 || c > MAXN);
}

/// <summary>
/// Input of the initial data: matrix dimensions and the way of creating them
/// </summary>
void input()
{
    inputSize('A', rowsA, colsA);
    inputSize('B', rowsB, colsB);
    do
    {
        cout << "Choose the way of creating the matrices:" << endl
            << "1 - keyboard input" << endl
            << "2 - generation of pseudo-random numbers in a given range" << endl;
        cin >> choose;
    } while (choose != 1 && choose != 2);
    if (choose == 2)
    {
        do
        {
            cout << "Enter the range limits (minimum and maximum):" << endl;
            cin >> lo >> hi;
        } while (lo > hi);
    }
    cout << "=============================================" << endl;
}

/// <summary>
/// Keyboard input of a matrix
/// </summary>
/// <param name="m">matrix</param>
/// <param name="r">number of rows</param>
/// <param name="c">number of columns</param>
/// <param name="name">matrix name</param>
void byHands(int m[][MAXN], int r, int c, char name)
{
    cout << "Enter the elements of matrix " << name << " (" << r << "x" << c << ") separated by spaces:" << endl;
    for (int i = 0; i < r; i++)         // outer loop over rows
        for (int j = 0; j < c; j++)     // inner loop over columns
            cin >> m[i][j];
}

/// <summary>
/// Generation of a matrix with pseudo-random numbers in the range [lo, hi]
/// </summary>
/// <param name="m">matrix</param>
/// <param name="r">number of rows</param>
/// <param name="c">number of columns</param>
void byRandom(int m[][MAXN], int r, int c)
{
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            m[i][j] = rand() % (hi - lo + 1) + lo;      // from lo to hi
}

/// <summary>
/// Prints a matrix as a table
/// </summary>
/// <param name="m">matrix</param>
/// <param name="r">number of rows</param>
/// <param name="c">number of columns</param>
void printMatrix(int m[][MAXN], int r, int c)
{
    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
            cout << setw(6) << m[i][j];     // print the row elements
        cout << endl;                       // move the cursor to a new line
    }
}

/// <summary>
/// Computes the sum and the difference of matrices A and B
/// </summary>
void calcSumDiff()
{
    for (int i = 0; i < rowsA; i++)
        for (int j = 0; j < colsA; j++)
        {
            S[i][j] = A[i][j] + B[i][j];
            D[i][j] = A[i][j] - B[i][j];
        }
}

/// <summary>
/// Checks matrices A and B for equality (the dimensions are the same)
/// </summary>
void checkEqual()
{
    equalAB = true;
    for (int i = 0; i < rowsA; i++)
        for (int j = 0; j < colsA; j++)
            if (A[i][j] != B[i][j])
                equalAB = false;            // different elements found
}

/// <summary>
/// main function
/// </summary>
/// <returns> function return code </returns>
int main()
{
    SetConsoleCP(65001);       // set UTF-8 encoding for the input stream
    SetConsoleOutputCP(65001); // set UTF-8 encoding for the output stream
    identification();          // author identification and problem statement
    input();                   // input of the initial data
    if (choose == 1)
    {
        byHands(A, rowsA, colsA, 'A');  // keyboard input of matrix A
        byHands(B, rowsB, colsB, 'B');  // keyboard input of matrix B
    }
    else
    {
        srand((unsigned)time(NULL));    // initialize the random number generator
        byRandom(A, rowsA, colsA);      // generate matrix A
        byRandom(B, rowsB, colsB);      // generate matrix B
    }
    cout << "Matrix A (" << rowsA << "x" << colsA << "):" << endl;
    printMatrix(A, rowsA, colsA);
    cout << "Matrix B (" << rowsB << "x" << colsB << "):" << endl;
    printMatrix(B, rowsB, colsB);
    if (rowsA != rowsB || colsA != colsB)
    {
        cout << "The matrix dimensions differ: addition, subtraction and comparison are impossible." << endl;
        cout << "The matrices are not equal." << endl;
    }
    else
    {
        calcSumDiff();         // sum and difference
        checkEqual();          // equality check
        cout << "Sum A + B:" << endl;
        printMatrix(S, rowsA, colsA);
        cout << "Difference A - B:" << endl;
        printMatrix(D, rowsA, colsA);
        if (equalAB)
            cout << "Matrices A and B are equal." << endl;
        else
            cout << "Matrices A and B are not equal." << endl;
    }
    system("pause");
}
