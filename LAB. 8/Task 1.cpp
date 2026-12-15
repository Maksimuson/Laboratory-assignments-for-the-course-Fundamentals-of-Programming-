//  Лабораторна робота №8. Завдання 6*. Розріджена матриця у форматі CRS, покажчики
//  Меню: 1 - генерація розрідженої матриці (парна кількість рядків, нулів > 60%) у форматі CRS,
//        2 - вивід матриці,
//        3 - вивід масивів AN, JA, IA,
//        4 - скалярні добутки i-го та (i+1)-го рядків (розріджений алгоритм),
//        5 - те саме (стандартний алгоритм),
//        6 - порівняння часу та пам'яті.
//  Використання STL заборонено. Меню - через покажчики на функції,
//  пам'ять - динамічна, доступ до елементів - через покажчики.

#include <iostream> //підключення бібліотеки потокового введення-виведення
#include <iomanip>  //setw
#include <cstdlib>  //rand, srand, system
#include <ctime>    //time
#include <windows.h>
using namespace std;

int rows, cols;         // розміри матриці
int nnz;                // кількість ненульових елементів
int** a = nullptr;      // матриця
int* AN = nullptr;      // значення ненульових елементів
int* JA = nullptr;      // номери стовпців ненульових елементів
int* IA = nullptr;      // індекси початку рядків в AN (rows + 1 елемент)

/// <summary>
/// Ідентифікація автора та умови задачі
/// </summary>
void identification()
{
    cout << "lab8 var 6 task 1: Автор Шмаков Максим, КНУ ім. Т. Шевченка, каф. ПСТ" << endl;
    cout << "Розріджена матриця у форматі CRS. Скалярні добутки i-го та (i+1)-го рядків." << endl << endl;
}

/// <summary>
/// звільнення пам'яті
/// </summary>
void freeAll()
{
    for (int** p = a; a != nullptr && p < a + rows; p++)
        delete[] * p;
    delete[] a;
    delete[] AN;
    delete[] JA;
    delete[] IA;
    a = nullptr;
    AN = JA = IA = nullptr;
}

/// <summary>
/// створення нульової матриці
/// </summary>
/// <returns>покажчик на матрицю</returns>
int** createMatrix(int r, int c)
{
    int** m = new int* [r];
    for (int** p = m; p < m + r; p++)
    {
        *p = new int[c];
        for (int* q = *p; q < *p + c; q++)
            *q = 0;
    }
    return m;
}

/// <summary>
/// переведення матриці у формат CRS (заповнює AN, JA, IA)
/// </summary>
void buildCRS()
{
    nnz = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (*(*(a + i) + j) != 0)
                nnz++;
    AN = new int[nnz];
    JA = new int[nnz];
    IA = new int[rows + 1];
    int k = 0;
    for (int i = 0; i < rows; i++)
    {
        *(IA + i) = k;                          //з цього елемента починається i-й рядок
        for (int j = 0; j < cols; j++)
        {
            int v = *(*(a + i) + j);
            if (v != 0)
            {
                *(AN + k) = v;
                *(JA + k) = j;
                k++;
            }
        }
    }
    *(IA + rows) = nnz;                         //кінцевий елемент
}

/// <summary>
/// скалярні добутки i-го та (i+1)-го рядків - стандартний алгоритм
/// </summary>
/// <returns>покажчик на масив результатів (rows-1 елемент)</returns>
int* standardProducts()
{
    int* res = new int[rows - 1];
    for (int i = 0; i < rows - 1; i++)
    {
        int s = 0;
        for (int j = 0; j < cols; j++)
            s += *(*(a + i) + j) * *(*(a + i + 1) + j);
        *(res + i) = s;
    }
    return res;
}

/// <summary>
/// скалярні добутки i-го та (i+1)-го рядків - алгоритм для розріджених матриць
/// </summary>
/// <returns>покажчик на масив результатів (rows-1 елемент)</returns>
int* sparseProducts()
{
    int* res = new int[rows - 1];
    for (int i = 0; i < rows - 1; i++)
    {
        int p = *(IA + i);                      //поточний елемент i-го рядка
        int q = *(IA + i + 1);                  //поточний елемент (i+1)-го рядка
        int s = 0;
        while (p < *(IA + i + 1) && q < *(IA + i + 2))
        {
            if (*(JA + p) == *(JA + q))         //однакові стовпці - перемножуємо
            {
                s += *(AN + p) * *(AN + q);
                p++;
                q++;
            }
            else if (*(JA + p) < *(JA + q))
                p++;
            else
                q++;
        }
        *(res + i) = s;
    }
    return res;
}

/// <summary>
/// виведення результатів скалярних добутків
/// </summary>
void printResult(const char* title, int* res)
{
    cout << title << endl;
    for (int i = 0; i < rows - 1; i++)
        cout << "рядок " << i + 1 << " * рядок " << i + 2 << " = " << *(res + i) << endl;
}

/// <summary>
/// команда 1: генерація матриці
/// </summary>
void cmdGenerate()
{
    freeAll();
    do
    {
        cout << "Кількість рядків (парна, >= 2): ";
        cin >> rows;
    } while (rows < 2 || rows % 2 != 0);
    do
    {
        cout << "Кількість стовпців (>= 2): ";
        cin >> cols;
    } while (cols < 2);

    a = createMatrix(rows, cols);
    int count = rows * cols * 3 / 10;           //30% ненульових, тобто 70% нулів 
    while (count > 0)
    {
        int* cell = *(a + rand() % rows) + rand() % cols;
        if (*cell == 0)
        {
            *cell = rand() % 9 + 1;             //ненульове число від -9 до 9
            if (rand() % 2)
                *cell = -*cell;
            count--;
        }
    }
    buildCRS();
    cout << "Матрицю згенеровано, NNZ = " << nnz << " з " << rows * cols << endl;
}

/// <summary>
/// команда 2: виведення матриці
/// </summary>
void cmdPrintMatrix()
{
    if (a == nullptr) { cout << "Спочатку згенеруйте матрицю" << endl; return; }
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
            cout << setw(4) << *(*(a + i) + j);
        cout << endl;
    }
}

/// <summary>
/// команда 3: виведення масивів CRS
/// </summary>
void cmdPrintCRS()
{
    if (a == nullptr) { cout << "Спочатку згенеруйте матрицю" << endl; return; }
    cout << "AN: ";
    for (int* p = AN; p < AN + nnz; p++) cout << *p << " ";
    cout << endl << "JA: ";
    for (int* p = JA; p < JA + nnz; p++) cout << *p << " ";
    cout << endl << "IA: ";
    for (int* p = IA; p < IA + rows + 1; p++) cout << *p << " ";
    cout << endl;
}

/// <summary>
/// команда 4: розріджений алгоритм
/// </summary>
void cmdSparse()
{
    if (a == nullptr) { cout << "Спочатку згенеруйте матрицю" << endl; return; }
    int* res = sparseProducts();
    printResult("Розріджений алгоритм:", res);
    delete[] res;
}

/// <summary>
/// команда 5: стандартний алгоритм
/// </summary>
void cmdStandard()
{
    if (a == nullptr) { cout << "Спочатку згенеруйте матрицю" << endl; return; }
    int* res = standardProducts();
    printResult("Стандартний алгоритм:", res);
    delete[] res;
}

/// <summary>
/// поточний час у мікросекундах
/// </summary>
double nowUs()
{
    LARGE_INTEGER f, t;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&t);
    return 1e6 * t.QuadPart / f.QuadPart;
}

/// <summary>
/// команда 6: порівняння часу та пам'яті
/// </summary>
void cmdCompare()
{
    if (a == nullptr) { cout << "Спочатку згенеруйте матрицю" << endl; return; }
    const int REPEAT = 1000;                    //повтори для точнішого вимірювання

    double t = nowUs();
    for (int k = 0; k < REPEAT; k++)
        delete[] sparseProducts();
    double tSparse = (nowUs() - t) / REPEAT;

    t = nowUs();
    for (int k = 0; k < REPEAT; k++)
        delete[] standardProducts();
    double tStd = (nowUs() - t) / REPEAT;

    cout << "Час, мкс:      розріджений = " << tSparse << ", стандартний = " << tStd << endl;
    cout << "Пам'ять, байт: розріджений = " << (2 * nnz + rows + 1) * sizeof(int)
        << ", стандартний = " << (rows * cols * sizeof(int) + rows * sizeof(int*)) << endl;
}

/// <summary>
/// основна функція
/// </summary>
/// <returns> код повернення функції</returns>
int main()
{
    SetConsoleCP(65001);       // встановлення кодування UTF-8 в потік введення
    SetConsoleOutputCP(65001); // встановлення кодування UTF-8 в потік виведення
    srand((unsigned)time(NULL));
    identification();          // ідентифікація автора та умови задачі

    void (*menu[])() = { cmdGenerate, cmdPrintMatrix, cmdPrintCRS, cmdSparse, cmdStandard, cmdCompare };
    int choice;
    do
    {
        cout << endl << "1 - генерація матриці (CRS)" << endl
            << "2 - вивід матриці" << endl
            << "3 - вивід AN, JA, IA" << endl
            << "4 - скалярні добутки (розріджений алгоритм)" << endl
            << "5 - скалярні добутки (стандартний алгоритм)" << endl
            << "6 - порівняння часу та пам'яті" << endl
            << "0 - вихід" << endl << "Ваш вибір: ";
        cin >> choice;
        if (choice >= 1 && choice <= 6)
            (*(menu + choice - 1))();           // виклик команди через покажчик на функцію
    } while (choice != 0);

    freeAll();
    system("pause");
}