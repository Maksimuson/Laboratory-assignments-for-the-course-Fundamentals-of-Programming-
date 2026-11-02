//  Task 6.1. Basic operations on one-dimensional arrays
//  Create a one-dimensional array of integers, the number of elements is entered from the keyboard.
//  Provide a menu for choosing how to create the array: keyboard input
//  or generation of pseudo-random numbers.
//  Compute the number of elements in the longest run.
//  A run is a sequence of identical elements located one after another.
//  Print the array, all runs of identical elements and the length of the longest run.

#include <iostream> // stream input/output library
#include <cstdlib>  // rand, srand, system
#include <ctime>    // time
#include <windows.h>
using namespace std;

const int MAXN = 1000; // maximum allowed number of elements
const int RANGE = 5;   // numbers are generated in the range from 1 to RANGE
int n;                 // number of array elements
int choose;            // way of creating the array
int mas[MAXN];         // array of integers
int maxLen;            // length of the longest run

/// <summary>
/// Author identification and problem statement
/// </summary>
void identification()
{
    cout << "lab6 var 6 task 1: Author Maksim Shmakov, Taras Shevchenko National University of Kyiv, Dept. of PST" << endl;
    cout << "Create an array of integers (keyboard input or generation)." << endl
        << "Find the length of the longest run of identical consecutive elements." << endl
        << "Print the array, all longest runs and their length." << endl << endl;
}

/// <summary>
/// Input of the initial data: number of elements and the way of creating the array
/// </summary>
void input()
{
    do
    {
        cout << "Enter the number of array elements (from 1 to " << MAXN << "):" << endl;
        cin >> n;
    } while (n < 1 || n > MAXN);
    do
    {
        cout << "Choose the way of creating the array:" << endl
            << "1 - keyboard input" << endl
            << "2 - generation of pseudo-random numbers" << endl;
        cin >> choose;
    } while (choose != 1 && choose != 2);
    cout << "=============================================" << endl;
}

/// <summary>
/// Keyboard input of the array
/// </summary>
void byHands()
{
    cout << "Enter " << n << " array elements:" << endl;
    for (int i = 0; i < n; i++)
        cin >> mas[i];
    cout << "Entered array" << endl;
}

/// <summary>
/// Generation of the array with pseudo-random numbers
/// </summary>
void byRandom()
{
    srand((unsigned)time(NULL));        // initialize the random number generator
    for (int i = 0; i < n; i++)
        mas[i] = rand() % RANGE + 1;    // from 1 to RANGE
}

/// <summary>
/// Prints the array
/// </summary>
void printArray()
{
    cout << "Array: ";
    for (int i = 0; i < n; i++)
        cout << mas[i] << "  ";
    cout << endl;
}

/// <summary>
/// Finds the length of the longest run of identical elements
/// </summary>
void findLongest()
{
    int len = 1;
    maxLen = 1;
    for (int i = 1; i < n; i++)
    {
        if (mas[i] == mas[i - 1])
            len++;                      // the run continues
        else
            len = 1;                    // a new run starts
        if (len > maxLen)
            maxLen = len;               // update the current maximum
    }
}

/// <summary>
/// Prints all runs whose length equals the length of the longest one
/// </summary>
void printSeries()
{
    int count = 0;                      // number of longest runs
    int i = 0;
    cout << "All longest runs:" << endl;
    while (i < n)
    {
        int j = i;
        while (j + 1 < n && mas[j + 1] == mas[i])
            j++;                        // end of the current run
        if (j - i + 1 == maxLen)
        {
            cout << "  ";
            for (int k = i; k <= j; k++)
                cout << mas[k] << " ";
            cout << "(positions " << i + 1 << ".." << j + 1 << ")" << endl;
            count++;
        }
        i = j + 1;
    }
    cout << "Number of longest runs: " << count << endl;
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
    printArray();              // print the array
    findLongest();             // find the longest run length
    printSeries();             // print the runs
    cout << "Length of the longest run: " << maxLen << endl;
    system("pause");
}
