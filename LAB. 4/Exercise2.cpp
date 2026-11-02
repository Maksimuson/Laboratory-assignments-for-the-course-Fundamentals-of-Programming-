// Continued fraction expressing the number sqrt(3):
//
// sqrt(3) = 1 + 1/(1 + 1/(2 + 1/(1 + 1/(2 + ...))))
//
// Coefficients: a0 = 1, then 1, 2, 1, 2, ... (a(n) = 1 for odd n, 2 for even n >= 2)
// The accuracy t is entered from the keyboard, e.g. 10^-5

#include <iostream> // stream input/output library
#include <iomanip>  // output formatting library
#include <cmath>    // math functions library, or <math.h> for C
#include <windows.h>
using namespace std;

double y,      // current approximate value of the continued fraction
yPrev,         // previous approximate value
st,            // value of sqrt(3) computed with the standard sqrt() function
error,         // error
t;             // calculation accuracy
int n;         // step number (convergent number)

/// <summary>
/// Author identification and problem statement
/// </summary>
void identification()
{
    cout << "lab4: Author Maksim Shmakov, Taras Shevchenko National University of Kyiv, Dept. of PST" << endl;
    cout << "Compute the infinite continued fraction expressing the number sqrt(3):" << endl
        << "                1" << endl
        << "  1 + ---------------------" << endl
        << "                  1" << endl
        << "      1 + ---------------" << endl
        << "                    1" << endl
        << "          2 + -----------" << endl
        << "                      1" << endl
        << "              1 + -------" << endl
        << "                  2 + ..." << endl;
    cout << "The calculation accuracy is entered from the keyboard" << endl << endl;
}

/// <summary>
/// Input of the initial data
/// </summary>
void input()
{
    cout << "Enter the calculation accuracy, e.g. 10^-5 (0.00001)" << endl;
    cin >> t;
    cout << "=========================================================" << endl;
    cout << "  n        y        standard value      error   " << endl;
    cout << "=========================================================" << endl;
}

/// <summary>
/// Prints the results to a table
/// </summary>
void outputResult()
{
    cout << setw(3) << n << setw(15) << setprecision(8) << y
        << setw(15) << st << setw(15) << setprecision(5) << error << endl;
}

/// <summary>
/// Computes the continued fraction using recurrence relations for convergents
/// p(n) = a(n) * p(n-1) + p(n-2)
/// q(n) = a(n) * q(n-1) + q(n-2)
/// n-th approximation y = p(n) / q(n)
/// The calculation ends when |y(n) - y(n-1)| < t
/// </summary>
void solution()
{
    st = sqrt(3.0);              // exact value by the standard function
    double pPrev = 1, qPrev = 0; // p(-1) = 1, q(-1) = 0
    double p = 1, q = 1;         // p(0) = a0 = 1, q(0) = 1
    n = 0;
    y = p / q;                   // initial approximation
    error = fabs(st - y);
    outputResult();
    do
    {
        yPrev = y;
        n++;
        int a = (n % 2 == 1) ? 1 : 2; // coefficient a(n): 1, 2, 1, 2, ...
        double pNew = a * p + pPrev;
        double qNew = a * q + qPrev;
        pPrev = p; qPrev = q;
        p = pNew;  q = qNew;
        y = p / q;                    // new approximation of the fraction value
        error = fabs(st - y);         // difference between the exact and approximate values
        outputResult();
    } while (fabs(y - yPrev) >= t && n < 1000); // while the change of value exceeds the accuracy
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
    solution();                // compute the continued fraction and determine the calculation error
    cout << endl << "Result: sqrt(3) ~ " << setprecision(8) << y
        << ", number of steps n = " << n << endl;
    system("pause");
}
