//  Task 6.2. Sorting and searching algorithms
//  Create a one-dimensional array of integers, the number of elements is entered from the keyboard.
//  Provide a menu for choosing how to create the array: keyboard input
//  or generation of pseudo-random numbers.
//  Sort the array using the even-odd sort algorithm.
//  Search the array using the search algorithm for a sorted rotated array.
//  Provide output of intermediate results during the sorting iterations.
//  Determine the efficiency of sorting (number of comparisons and swaps) and of searching (number of comparisons).

#include <iostream> // stream input/output library
#include <cstdlib>  // rand, srand, system
#include <ctime>    // time
#include <windows.h>
using namespace std;

const int MAXN = 1000; // maximum allowed number of elements
const int RANGE = 50;  // numbers are generated in the range from 1 to RANGE
int n;                 // number of array elements
int choose;            // way of creating the array
int mode;              // output mode: 1 - result only, 2 - with intermediate iterations
int k;                 // array rotation amount
int x;                 // element being searched for
int mas[MAXN];         // array of integers
long long cmpSort;     // number of comparisons during sorting
long long swapSort;    // number of swaps during sorting
long long cmpSearch;   // number of comparisons during searching

/// <summary>
/// Author identification and problem statement
/// </summary>
void identification()
{
    cout << "lab6 var 6 task 2: Author Maksim Shmakov, Taras Shevchenko National University of Kyiv, Dept. of PST" << endl;
    cout << "Sort the array with the even-odd sort." << endl
        << "Perform a search in a sorted rotated array." << endl << endl;
}

/// <summary>
/// Input of the initial data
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
    do
    {
        cout << "Choose the output mode:" << endl
            << "1 - sorted array only" << endl
            << "2 - with intermediate iterations" << endl;
        cin >> mode;
    } while (mode != 1 && mode != 2);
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
    for (int i = 0; i < n; i++)
        cout << mas[i] << "  ";
    cout << endl;
}

/// <summary>
/// Swaps two array elements by their indices
/// </summary>
void swapElems(int i, int j)
{
    int tmp = mas[i];
    mas[i] = mas[j];
    mas[j] = tmp;
}

/// <summary>
/// Even-odd sort
/// </summary>
void evenOddSort()
{
    bool sorted = false;
    int iter = 0;
    cmpSort = 0;
    swapSort = 0;
    while (!sorted)
    {
        sorted = true;
        // odd phase: pairs (1,2), (3,4), ...
        for (int i = 1; i + 1 < n; i += 2)
        {
            cmpSort++;                        // comparison
            if (mas[i] > mas[i + 1])
            {
                swapElems(i, i + 1);
                swapSort++;                   // swap
                sorted = false;
            }
        }
        // even phase: pairs (0,1), (2,3), ...
        for (int i = 0; i + 1 < n; i += 2)
        {
            cmpSort++;
            if (mas[i] > mas[i + 1])
            {
                swapElems(i, i + 1);
                swapSort++;
                sorted = false;
            }
        }
        iter++;
        if (mode == 2 && !sorted)
        {
            cout << "Iteration " << iter << ": ";
            printArray();
        }
    }
    cout << "Number of iterations: " << iter << endl;
}

/// <summary>
/// Rotates the array to the left by k positions
/// </summary>
void rotateArray()
{
    int tmp[MAXN];
    for (int i = 0; i < n; i++)
        tmp[i] = mas[(i + k) % n];
    for (int i = 0; i < n; i++)
        mas[i] = tmp[i];
}

/// <summary>
/// Search in a sorted rotated array
/// the elements are compared with the first element mas[0] to determine
/// in which part (left or right of the rotation point) the middle element lies
/// returns the index of the element or -1 if the element is not found
/// </summary>
int rotatedSearch(int target)
{
    cmpSearch = 0;
    int lo = 0, hi = n - 1;
    while (lo <= hi)
    {
        int mid = (lo + hi) / 2;
        cmpSearch++;
        if (mas[mid] == target)
            return mid;

        cmpSearch++;
        if (mas[mid] >= mas[0])                     // mid is in the left sorted part
        {
            cmpSearch++;
            if (target >= mas[0] && target < mas[mid])
                hi = mid - 1;                       // the target is to the left of mid
            else
                lo = mid + 1;
        }
        else                                        // mid is in the right sorted part
        {
            cmpSearch++;
            if (target < mas[0] && target > mas[mid])
                lo = mid + 1;                       // the target is to the right of mid
            else
                hi = mid - 1;
        }
    }
    return -1;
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

    cout << "Original array: ";
    printArray();

    cout << "Even-odd sort:" << endl;
    evenOddSort();
    cout << "Sorted array: ";
    printArray();
    cout << "Sorting efficiency: comparisons = " << cmpSort
        << ", swaps = " << swapSort << endl;
    cout << "=============================================" << endl;

    cout << "Enter the rotation amount k (from 0 to " << n - 1 << "): ";
    cin >> k;
    k = ((k % n) + n) % n;
    rotateArray();
    cout << "Rotated array: ";
    printArray();

    cout << "Enter the element to search for: ";
    cin >> x;
    int pos = rotatedSearch(x);
    if (pos != -1)
        cout << "Element " << x << " found at position " << pos + 1 << endl;
    else
        cout << "Element " << x << " not found" << endl;
    cout << "Search efficiency: comparisons = " << cmpSearch << endl;

    system("pause");
    return 0;
}
