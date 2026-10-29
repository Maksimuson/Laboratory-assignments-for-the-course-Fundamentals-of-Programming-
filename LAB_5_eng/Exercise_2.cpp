//  Sequences of zeros and ones
//  Enter two natural numbers a and b from the keyboard. Determine the number of sequences
//  consisting of a zeros and b ones in which no two zeros are adjacent.
//  Print the sequences found.
//  Using recursion is mandatory, arrays and strings are forbidden.

#include <iostream> // stream input/output library
#include <iomanip>  // output formatting library
#include <windows.h>
using namespace std;

int a;               // number of zeros
int b;               // number of ones
int len;             // sequence length (a + b)
unsigned long long cnt;       // number of sequences found

/// <summary>
/// Prints information about the author and the problem statement.
/// </summary>
void identification()
{
    cout << "lab5 task 2 var 10: Author Maksim Shmakov, Taras Shevchenko National University of Kyiv, Dept. of PST" << endl;
    cout << "Enter two natural numbers a and b from the keyboard. Determine the number" << endl
        << "of sequences of a zeros and b ones in which no two zeros" << endl
        << "are adjacent. Print the sequences found." << endl << endl;
}

/// <summary>
/// Reads the number of zeros and ones of the sequence from the keyboard.
/// </summary>
void input()
{
    cout << "Enter the number of zeros a and the number of ones b:" << endl;
    cin >> a >> b;
    cout << "=============================================" << endl;
}

/// <summary>
/// Checks whether the input values are valid for the problem.
/// </summary>
/// <returns>Returns true if a and b are natural numbers and their sum does not exceed 20; otherwise false.</returns>
bool check()
{
    if (a <= 0 || b <= 0)
    {
        cout << "Numbers a and b must be natural!" << endl;
        return false;
    }
    if (a + b > 20)
    {
        cout << "The sum a + b must not exceed 20!" << endl;
        return false;
    }
    return true;
}

/// <summary>
/// Recursively generates all possible sequences with the given number of zeros and ones
/// in which no two zeros are adjacent.
/// </summary>
/// <param name="zeros">Number of available zeros.</param>
/// <param name="ones">Number of available ones.</param>
/// <param name="lastZeros">Shows whether the last symbol of the current sequence is a zero.</param>
/// <param name="seq">Current number representing the generated sequence.</param>
void generate(int zeros, int ones, bool lastZeros, long long seq)
{

    if (zeros == 0 && ones == 0)
    {
        cnt++;
        cout << setfill('0') << setw(len) << seq << setfill(' ') << endl;
        return;
    }

    if (zeros > 0 && !lastZeros)
        generate(zeros - 1, ones, true, seq * 10);
    if (ones > 0)
        generate(zeros, ones - 1, false, seq * 10 + 1);
}

/// <summary>
/// Starts the generation of sequences, prints them to the screen and counts them.
/// </summary>
void solution()
{
    len = a + b;
    cnt = 0;
    cout << "Sequences found:" << endl;
    generate(a, b, false, 0);
    cout << "=============================================" << endl;
    cout << "Number of sequences: " << cnt << endl;
}

/// <summary>
/// Main function of the program that runs the input, the check and the computation.
/// </summary>
/// <returns>Returns 0 when the program finishes.</returns>
int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    identification();
    input();
    if (check())
        solution();
    system("pause");
    return 0;
}
