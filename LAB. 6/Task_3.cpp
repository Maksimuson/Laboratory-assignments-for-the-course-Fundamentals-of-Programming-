//  Task 6.3. Vector algebra, polynomials, algebraic equations
//  Enter or generate the coefficients of two polynomials P_m(x) and P_n(x), m > n > 2.
//  Find the quotient and the remainder of dividing P_m(x) by P_n(x).
//  Check: quotient * divisor + remainder = dividend.

#include <iostream> // stream input/output library
#include <cstdlib>  // rand, srand, system
#include <ctime>    // time
#include <cmath>    // fabs
#include <windows.h>
using namespace std;

const int MAXN = 100;  // maximum allowed number of coefficients
const int RANGE = 9;   // coefficients are generated in the range from -RANGE to RANGE

int m, n;              // degrees: m - dividend, n - divisor
int choose;            // way of creating the coefficients
double A[MAXN];        // coefficients of P_m(x), A[0] - at x^m
double B[MAXN];        // coefficients of P_n(x), B[0] - at x^n
double Q[MAXN];        // coefficients of the quotient, degree m-n
double R[MAXN];        // coefficients of the remainder, degree n-1
double W[MAXN];        // working copy of the dividend
double P[MAXN];        // product quotient * divisor + remainder

/// <summary>
/// Author identification and problem statement
/// </summary>
void identification()
{
    cout << "lab6 var 6 task 3: Author Maksim Shmakov, Taras Shevchenko National University of Kyiv, Dept. of PST" << endl;
    cout << "Enter or generate the coefficients of two polynomials P_m(x) and P_n(x), m > n > 2." << endl
        << "Find the quotient and the remainder of dividing P_m(x) by P_n(x)." << endl
        << "Check the result: quotient * divisor + remainder = dividend." << endl << endl;
}

/// <summary>
/// Input of the polynomial degrees and the way of creating the coefficients
/// </summary>
void input()
{
    do
    {
        cout << "Enter the degree of the divisor n (n > 2): ";
        cin >> n;
        cout << "Enter the degree of the dividend m (m > n): ";
        cin >> m;
    } while (n <= 2 || m <= n || m >= MAXN);

    do
    {
        cout << "Choose the way of creating the coefficients:" << endl
            << "1 - keyboard input" << endl
            << "2 - generation of pseudo-random numbers" << endl;
        cin >> choose;
    } while (choose != 1 && choose != 2);
    cout << "=============================================" << endl;
}

/// <summary>
/// Keyboard input of the coefficients
/// </summary>
void byHands()
{
    cout << "Enter " << m + 1 << " coefficients of P_m(x) (starting from x^" << m << "):" << endl;
    for (int i = 0; i <= m; i++)
        cin >> A[i];

    do
    {
        cout << "Enter " << n + 1 << " coefficients of P_n(x) (starting from x^" << n << "):" << endl;
        for (int i = 0; i <= n; i++)
            cin >> B[i];
        if (B[0] == 0)
            cout << "The leading coefficient of the divisor cannot be zero." << endl;
    } while (B[0] == 0);
}

/// <summary>
/// Generation of the coefficients with pseudo-random numbers
/// </summary>
void byRandom()
{
    srand((unsigned)time(NULL));        // initialize the random number generator
    for (int i = 0; i <= m; i++)
        A[i] = rand() % (2 * RANGE + 1) - RANGE;
    do
    {
        for (int i = 0; i <= n; i++)
            B[i] = rand() % (2 * RANGE + 1) - RANGE;
    } while (B[0] == 0);                // the leading coefficient of the divisor is not zero
}

/// <summary>
/// Prints a polynomial by its coefficients, starting from the highest one
/// </summary>
void printPoly(const char* name, double* p, int deg)
{
    cout << name << " (coefficients starting from x^" << deg << "):" << endl;
    for (int i = 0; i <= deg; i++)
        cout << p[i] << "  ";
    cout << endl;
}

/// <summary>
/// Long division of P_m(x) by P_n(x): finds the quotient Q and the remainder R
/// </summary>
void divide()
{
    for (int i = 0; i <= m; i++)
        W[i] = A[i];                    // working copy of the dividend

    for (int k = 0; k <= m - n; k++)
    {
        Q[k] = W[k] / B[0];             // next coefficient of the quotient
        for (int j = 0; j <= n; j++)
            W[k + j] -= Q[k] * B[j];    // subtract Q[k] * divisor
    }

    for (int j = 0; j < n; j++)
        R[j] = W[m - n + 1 + j];        // the remainder is the last n coefficients
}

/// <summary>
/// Check: quotient * divisor + remainder must equal the dividend
/// </summary>
void verify()
{
    for (int i = 0; i <= m; i++)
        P[i] = 0;

    for (int i = 0; i <= m - n; i++)
        for (int j = 0; j <= n; j++)
            P[i + j] += Q[i] * B[j];
    for (int j = 0; j < n; j++)
        P[m - n + 1 + j] += R[j];

    bool ok = true;
    for (int i = 0; i <= m; i++)
        if (fabs(P[i] - A[i]) > 1e-6)
            ok = false;

    cout << "Check: quotient * divisor + remainder = dividend" << endl;
    if (ok)
        cout << "Check passed." << endl;
    else
        cout << "Check failed." << endl;
}

/// <summary>
/// main function
/// </summary>
/// <returns> function return code </returns>
int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    identification();
    input();

    if (choose == 1)
        byHands();
    else
        byRandom();

    printPoly("P_m(x)", A, m);
    printPoly("P_n(x)", B, n);
    cout << "=============================================" << endl;

    divide();

    printPoly("Quotient Q(x)", Q, m - n);
    printPoly("Remainder R(x)", R, n - 1);
    cout << "=============================================" << endl;

    verify();

    system("pause");
    return 0;
}
