//  Pascal's triangle
//            / 1,                          if j = 0 or j = i
//  f(i, j) = |
//            \ f(i-1, j-1) + f(i-1, j),    otherwise
//  Print the first n rows of Pascal's triangle using recursive and iterative approaches,
//  compare efficiency (recursion depth, number of calls, number of loop iterations)

#include <iostream> // stream input/output library
#include <iomanip>  // output formatting library
#include <vector>   // dynamic arrays library
#include <windows.h>
using namespace std;

int n;               // number of rows of Pascal's triangle
int depth;           // current recursion depth
int maxDepth;        // maximum recursion depth
long long calls;     // number of recursive calls
long long iterations;// number of loop iterations in the iterative solution
const int W = 6;     // field width for printing one number

/// <summary>
/// Author identification and problem statement
/// </summary>
void identification()
{
    cout << "lab5 var 10: Author Maksim Shmakov, Taras Shevchenko National University of Kyiv, Dept. of PST" << endl;
    cout << "Print the first n rows of Pascal's triangle" << endl
        << "using the recursive definition of its elements" << endl
        << "          { 1,                       if j = 0 or j = i" << endl
        << "f(i, j) = |" << endl
        << "          { f(i-1, j-1) + f(i-1, j), otherwise" << endl;
    cout << "Implement recursive and iterative solutions of the problem," << endl
        << "compare their efficiency (recursion depth, number of iterations)" << endl << endl;
}

/// <summary>
/// Input of the initial data
/// </summary>
void input()
{
    cout << "Enter the number of rows of Pascal's triangle:" << endl;
    cin >> n;
    cout << "=============================================" << endl;
}

/// <summary>
/// Recursive computation of a Pascal's triangle element
/// f(i, j) = f(i-1, j-1) + f(i-1, j)
/// </summary>
/// <param name="i"> row number </param>
/// <param name="j"> element number in the row </param>
/// <returns> value of the element f(i, j) </returns>
long long pascalRec(int i, int j)
{
    calls++;                                  // count the calls
    depth++;                                  // increase the current recursion depth
    if (depth > maxDepth)
        maxDepth = depth;                     // remember the maximum depth
    long long res;
    if (j == 0 || j == i)                     // base case
        res = 1;
    else
        res = pascalRec(i - 1, j - 1) + pascalRec(i - 1, j); // recurrence relation
    depth--;                                  // leave the recursion level
    return res;
}

/// <summary>
/// Prints one row of Pascal's triangle with an indent for centering
/// </summary>
/// <param name="row"> triangle row </param>
void printRow(const vector<long long>& row)
{
    int i = (int)row.size() - 1;
    cout << setw((n - 1 - i) * W / 2) << "";  // left indent
    for (int j = 0; j <= i; j++)
        cout << setw(W) << row[j];
    cout << endl;
}

/// <summary>
/// Recursive solution: every element is computed by the pascalRec function
/// </summary>
void solutionRecursive()
{
    depth = 0;
    maxDepth = 0;
    calls = 0;
    cout << "Recursive solution:" << endl;
    for (int i = 0; i < n; i++)
    {
        vector<long long> row(i + 1);
        for (int j = 0; j <= i; j++)
            row[j] = pascalRec(i, j);
        printRow(row);
    }
    cout << "Maximum recursion depth: " << maxDepth << endl;
    cout << "Number of recursive calls: " << calls << endl << endl;
}

/// <summary>
/// Iterative solution: the next row is built from the previous one in a single array
/// </summary>
void solutionIterative()
{
    iterations = 0;
    vector<long long> row(n, 0);
    cout << "Iterative solution:" << endl;
    for (int i = 0; i < n; i++)
    {
        row[i] = 1;                       // last element of the row
        for (int j = i - 1; j >= 1; j--)  // inner elements are computed from right to left
        {
            row[j] += row[j - 1];         // f(i, j) = f(i-1, j) + f(i-1, j-1)
            iterations++;                 // count the iterations
        }
        row[0] = 1;                       // first element of the row
        vector<long long> cur(row.begin(), row.begin() + i + 1);
        printRow(cur);
    }
    cout << "Number of loop iterations: " << iterations << endl << endl;
}

/// <summary>
/// Comparison of the efficiency of the recursive and iterative implementations
/// </summary>
void comparison()
{
    cout << "=============================================" << endl;
    cout << "Efficiency comparison (n = " << n << ")" << endl;
    cout << "Recursion: depth " << maxDepth << ", calls " << calls << endl;
    cout << "Iteration: iterations " << iterations << endl;
    if (iterations > 0)
        cout << "There are " << fixed << setprecision(2)
        << (double)calls / iterations << " times more recursive calls than iterations" << endl;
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
    solutionRecursive();       // recursive solution
    solutionIterative();       // iterative solution
    comparison();              // efficiency comparison
    system("pause");
}
