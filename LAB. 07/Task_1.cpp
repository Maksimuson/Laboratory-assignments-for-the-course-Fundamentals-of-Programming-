//  Task 7.1. Basic operations on two-dimensional arrays (matrices)
//  Create a square matrix whose dimension n>=3 is entered from the keyboard.
//  Provide a menu for choosing how to create the matrix: keyboard input
//  or generation of pseudo-random positive and negative numbers.
//  In the created square matrix find the maximum and minimum elements and their indices.
//  Swap the rows containing the maximum and minimum elements.
//  If the maximum and minimum elements are in the same column of the matrix,
//  find the sum of the elements of this column, otherwise find the sum of the elements
//  located above the main diagonal.
//  Print the input matrix as a table, the maximum and minimum elements
//  and their indices, the matrix after swapping the rows, and the sums found.
//  Using STL, vectors, pointers, dynamic arrays, new, delete is forbidden.

#include <iostream> // stream input/output library
#include <iomanip>  // setw
#include <cstdlib>  // rand, srand, system
#include <ctime>    // time
#include <windows.h>
using namespace std;

const int MAXN = 10;  // maximum allowed matrix dimension
const int RANGE = 50; // numbers are generated in the range from -RANGE to RANGE
int n;                // dimension of the square matrix
int choose;           // way of creating the matrix
int a[MAXN][MAXN];    // matrix of integers
int maxEl, minEl;     // maximum and minimum elements
int imax, jmax;       // indices of the maximum element
int imin, jmin;       // indices of the minimum element
int sum;              // the required sum

/// <summary>
/// Author identification and problem statement
/// </summary>
void identification()
{
    cout << "lab7 var 6 task 1: Author Maksim Shmakov, Taras Shevchenko National University of Kyiv, Dept. of PST" << endl;
    cout << "Create a square matrix (keyboard input or generation)." << endl
        << "Find the maximum and minimum elements, swap the rows that contain them." << endl
        << "If max and min are in the same column - find the sum of the column," << endl
        << "otherwise - the sum of the elements above the main diagonal." << endl << endl;
}

/// <summary>
/// Input of the initial data: matrix dimension and the way of creating it
/// </summary>
void input()
{
    do
    {
        cout << "Enter the matrix dimension n (from 3 to " << MAXN << "):" << endl;
        cin >> n;
    } while (n < 3 || n > MAXN);
    do
    {
        cout << "Choose the way of creating the matrix:" << endl
            << "1 - keyboard input" << endl
            << "2 - generation of pseudo-random numbers (positive and negative)" << endl;
        cin >> choose;
    } while (choose != 1 && choose != 2);
    cout << "=============================================" << endl;
}

/// <summary>
/// Keyboard input of the matrix
/// </summary>
void byHands()
{
    cout << "Enter the elements of the " << n << "x" << n << " matrix (separated by spaces):" << endl;
    for (int i = 0; i < n; i++)         // outer loop over rows
        for (int j = 0; j < n; j++)     // inner loop over columns
            cin >> a[i][j];
}

/// <summary>
/// Generation of the matrix with pseudo-random numbers
/// </summary>
void byRandom()
{
    srand((unsigned)time(NULL));                // initialize the random number generator
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            a[i][j] = rand() % (2 * RANGE + 1) - RANGE;   // from -RANGE to RANGE
}

/// <summary>
/// Prints the matrix as a table
/// </summary>
void printMatrix()
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            cout << setw(5) << a[i][j];     // print the row elements
        cout << endl;                       // move the cursor to a new line
    }
}

/// <summary>
/// Finds the maximum and minimum elements and their indices
/// </summary>
void findMaxMin()
{
    maxEl = minEl = a[0][0];            // initial values
    imax = jmax = imin = jmin = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
        {
            if (maxEl < a[i][j])
            {
                maxEl = a[i][j];        // remember the maximum element
                imax = i;               // and its indices
                jmax = j;
            }
            if (minEl > a[i][j])
            {
                minEl = a[i][j];        // remember the minimum element
                imin = i;               // and its indices
                jmin = j;
            }
        }
}

/// <summary>
/// Swaps the rows containing the maximum and minimum elements
/// </summary>
void swapRows()
{
    for (int j = 0; j < n; j++)
    {
        int tmp = a[imax][j];
        a[imax][j] = a[imin][j];
        a[imin][j] = tmp;
    }
}

/// <summary>
/// Computes the required sum
/// </summary>
void calcSum()
{
    sum = 0;
    if (jmax == jmin)
    {
        for (int i = 0; i < n; i++)         // sum of the column elements
            sum += a[i][jmax];
        cout << "Max and min are in the same column (" << jmax + 1 << "). Sum of the column elements: " << sum << endl;
    }
    else
    {
        for (int i = 0; i < n; i++)         // sum of the elements above the main diagonal
            for (int j = i + 1; j < n; j++)
                sum += a[i][j];
        cout << "Max and min are in different columns. Sum of the elements above the main diagonal: " << sum << endl;
    }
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
        byHands();             // keyboard input
    else
        byRandom();            // generation of pseudo-random numbers
    cout << "Input matrix:" << endl;
    printMatrix();             // print the input matrix
    findMaxMin();              // find max and min
    cout << "Maximum element: " << maxEl << " [" << imax + 1 << "][" << jmax + 1 << "]" << endl;
    cout << "Minimum element: " << minEl << " [" << imin + 1 << "][" << jmin + 1 << "]" << endl;
    swapRows();                // swap the rows
    cout << "Matrix after swapping rows " << imax + 1 << " and " << imin + 1 << ":" << endl;
    printMatrix();             // print the matrix after swapping the rows
    calcSum();                 // compute and print the sum
    system("pause");
}
