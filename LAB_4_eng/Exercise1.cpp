//    / cos^2(x) * cos(x^2),     if -1 <= x <= 1
// y= |
//    \ cos(x/2) / cos(x + 0.5), if 1 < x <= 2
// x between -2, 3, step = 0.5
// cos(x) = 1 - x^2/2! + x^4/4! - x^6/6! + ...

#include <iostream> // stream input/output library
#include <iomanip>  // output formatting library
#include <cmath>    // math functions library
#include <windows.h>
using namespace std;

double y,      // value computed with the Taylor series
st,            // value computed with the standard cos() function
x,             // function argument
xn,            // initial argument value
xk,            // final argument value
xs,            // argument step
error,         // error
t;             // accuracy for summing the Taylor series terms
bool flag;     // flag showing whether the function can be computed

/// <summary>
/// Author identification and problem statement
/// </summary>
void identification()
{
    cout << "lab4: Author Maksim Shmakov, Taras Shevchenko National University of Kyiv, Dept. of PST" << endl;
    cout << "Compute the function defined by the expression" << endl
        << "     { cos^2(x) * cos(x^2),     if -1 <= x <= 1" << endl
        << "y =  |" << endl
        << "     { cos(x/2) / cos(x + 0.5), if 1 < x <= 2" << endl
        << " x varies from -2 to 3 with step 0.5" << endl;
    cout << "Use the Taylor series expansion of cosine" << endl
        << "cos(x) = 1 - x^2/2! + x^4/4! - x^6/6! + ... " << endl << endl;
}

/// <summary>
/// Input of the initial data
/// </summary>
void input()
{
    cout << " Enter the initial value, final value and step of the function argument, e.g. -2 3 0.5" << endl;
    cin >> xn >> xk >> xs;
    cout << "Enter the calculation accuracy, e.g. 10^-5" << endl;
    cin >> t;
    cout << "=============================================" << endl;
    cout << "   x       y      standard value     error   " << endl;
    cout << "=============================================" << endl;
}

/// <summary>
/// Computes cosine using the Taylor series
/// cos(x) = 1 - x^2/2! + x^4/4! - x^6/6! + ...
/// recurrence relation: a(i) = -a(i-1) * x^2 / ((2i-1)*2i)
/// </summary>
/// <param name="a"> argument of cos(a) </param>
/// <returns> sum of the series terms </returns>
double cosTaylor(double a)
{
    double sum = 1;      // initial sum of the series terms
    double member = 1;   // initial value of the current series term
    int i = 1;           // series term number
    while (fabs(member) > t) // while the current term exceeds the accuracy
    {
        member *= -a * a / ((2 * i - 1) * (2 * i)); // current term by the Taylor formula
        sum += member;                              // accumulate the sum of the series terms
        i++;                                        // move to the next series term
    }
    return sum; // return the cosine value from the function
}

/// <summary>
/// Prints the results to a table = tabulation of the function over the given argument range
/// </summary>
void outputResult()
{
    if (flag) // if the function is defined, print its value
        cout << setw(5) << x << setw(10) << y << setw(15) << st << setw(15) << error << endl;
    else
        cout << setw(5) << x << " function not defined" << endl; // the function is not defined
}

/// <summary>
/// Computes the function by the Taylor formula, by the standard function, and the calculation error
/// </summary>
void solution()
{
    for (x = xn; x <= xk + 1e-9; x += xs) // loop over the function argument values
    {
        flag = true; // flag showing that the function is defined
        if (x >= -1 && x <= 1) // check the conditions for choosing the formula
        {
            double c1 = cosTaylor(x);
            y = c1 * c1 * cosTaylor(x * x);        // cos^2(x) * cos(x^2) by the Taylor formula
            st = cos(x) * cos(x) * cos(x * x);     // the same by the standard function
            error = fabs(st - y);                  // difference between the exact and approximate values
        }
        else if (x > 1 && x <= 2)
        {
            double den = cosTaylor(x + 0.5);
            if (fabs(den) < 1e-10) // division by zero
                flag = false;
            else
            {
                y = cosTaylor(x / 2) / den;        // cos(x/2) / cos(x+0.5) by the Taylor formula
                st = cos(x / 2) / cos(x + 0.5);
                error = fabs(st - y);
            }
        }
        else
            flag = false; // the function is not defined
        outputResult();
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
    solution();                // compute the function by the Taylor series, by the standard function and
    // determine the calculation error
    system("pause");
}
