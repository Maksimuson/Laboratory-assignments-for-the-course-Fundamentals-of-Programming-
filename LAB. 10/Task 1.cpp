#define _CRT_SECURE_NO_WARNINGS // вимкнути помилку C4996 для strcpy, strcat
// Завдання 10.5. Використання структур при обробці масивів
//  Створити масив структур. Кожна структура складається з таких елементів:
//  місто, інститут, факультет, список спеціальностей, план прийому на перший курс.
//  Реалізувати запити, визначивши:
//   a) список спеціальностей, що містять у своїй назві слова "комп'ютерний" або "автоматизований";
//   b) факультети й інститути, де є задана спеціальність;
//   c) факультет, інститут і місто, де на вказану користувачем спеціальність виділено найбільше місць.
//  Результати запитів вивести у вигляді таблиць.
//  Заборонено використовувати STL, методи класу string, ітератори.
//  Дозволено функції заголовних файлів string.h, ctype.h, stdlib.h

#include <iostream> // бібліотека потокового введення/виведення
#include <cstring>  // strlen, strcpy, strcat, strcmp, strstr
#include <cstdlib>  // system, rand, srand, atoi
#include <windows.h>
using namespace std;

const int MAXN = 20;  // максимальна кількість записів
const int MAXSP = 5;  // максимальна кількість спеціальностей в одному записі
const int MAXS = 60;  // максимальна довжина рядка (у байтах)

/// <summary>
/// Структура даних про факультет
/// </summary>
struct University
{
    char city[MAXS];          // місто
    char institute[MAXS];     // інститут
    char faculty[MAXS];       // факультет
    char spec[MAXSP][MAXS];   // список спеціальностей
    int specCount;            // кількість спеціальностей
    int plan;                 // план прийому на перший курс
};

University univ[MAXN];        // масив структур
int n;                        // кількість записів
int choose;                   // пункт меню

// дані для генерації випадкових записів
const char* CITIES[4] = { "Київ", "Львів", "Харків", "Одеса" };
const char* INSTS[4] = { "Інститут інформатики", "Інститут технологій", "Інститут права", "Інститут економіки" };
const char* FACS[4] = { "Факультет ІТ", "Факультет кібернетики", "Факультет автоматики", "Факультет управління" };
const char* SPECS[8] = { "Комп'ютерні науки", "Автоматизоване управління", "Інженерія ПЗ", "Кібербезпека",
                         "Економіка", "Право", "Комп'ютерна інженерія", "Автоматизований дизайн" };

/// <summary>
/// Ідентифікація автора та постановка задачі
/// </summary>
void identification()
{
    cout << "lab10 task 5: Автор Максим Шмаков, Київський національний університет імені Тараса Шевченка, кафедра ПСТ" << endl;
    cout << "Створити масив структур (місто, інститут, факультет, список спеціальностей, план прийому)." << endl
        << "Виконати запити: спеціальності з \"комп'ютерний\"/\"автоматизований\"," << endl
        << "факультети та інститути із заданою спеціальністю," << endl
        << "місце з найбільшим планом прийому на задану спеціальність." << endl << endl;
}

/// <summary>
/// Кількість символів у рядку UTF-8
/// </summary>
int strLen8(const char* s)
{
    int c = 0;
    for (; *s; s++)
        if (((unsigned char)*s & 0xC0) != 0x80) c++;
    return c;
}

/// <summary>
/// Виведення комірки таблиці з вирівнюванням за шириною w
/// </summary>
void cell(const char* s, int w)
{
    cout << s;
    for (int i = strLen8(s); i < w; i++) cout << ' ';
    cout << " | ";
}

/// <summary>
/// Виведення числової комірки таблиці з вирівнюванням за шириною w
/// </summary>
void cellNum(int v, int w)
{
    cout << v;
    int d = 1;                              // кількість цифр числа
    for (int t = v; t >= 10; t /= 10) d++;
    for (; d < w; d++) cout << ' ';
    cout << " | ";
}

/// <summary>
/// Виведення горизонтальної лінії таблиці
/// </summary>
void line(int w)
{
    for (int i = 0; i < w; i++) cout << '-';
    cout << endl;
}

/// <summary>
/// Зчитування цілого числа
/// </summary>
int readInt(const char* msg)
{
    char buf[20];
    cout << msg;
    cin.getline(buf, 20);
    return atoi(buf);
}

/// <summary>
/// Зчитування рядка
/// </summary>
void readStr(const char* msg, char* s)
{
    cout << msg;
    cin.getline(s, MAXS);
}

/// <summary>
/// Перевіряє, чи є в записі задана спеціальність
/// </summary>
/// <param name="p"> вказівник на запис </param>
/// <param name="name"> назва спеціальності </param>
bool hasSpec(const University* p, const char* name)
{
    for (int j = 0; j < p->specCount; j++)
        if (strcmp(p->spec[j], name) == 0) return true;
    return false;
}

/// <summary>
/// Створення масиву структур введенням з клавіатури
/// </summary>
void inputKeyboard()
{
    n = readInt("Кількість записів (1-20): ");
    if (n < 1 || n > MAXN) { n = 0; cout << "Невірна кількість!" << endl; return; }
    for (int i = 0; i < n; i++)
    {
        University* p = univ + i;
        cout << "--- Запис " << i + 1 << " ---" << endl;
        readStr("Місто: ", p->city);
        readStr("Інститут: ", p->institute);
        readStr("Факультет: ", p->faculty);
        p->specCount = readInt("Кількість спеціальностей (1-5): ");
        if (p->specCount < 1) p->specCount = 1;
        if (p->specCount > MAXSP) p->specCount = MAXSP;
        for (int j = 0; j < p->specCount; j++)
            readStr("Спеціальність: ", p->spec[j]);
        p->plan = readInt("План прийому: ");
    }
}

/// <summary>
/// Створення масиву структур за допомогою генератора псевдовипадкових чисел
/// </summary>
void inputRandom()
{
    n = readInt("Кількість записів (1-20): ");
    if (n < 1 || n > MAXN) { n = 0; cout << "Невірна кількість!" << endl; return; }
    srand(GetTickCount());
    for (int i = 0; i < n; i++)
    {
        University* p = univ + i;
        strcpy(p->city, CITIES[rand() % 4]);
        strcpy(p->institute, INSTS[rand() % 4]);
        strcpy(p->faculty, FACS[rand() % 4]);
        p->specCount = 2 + rand() % 3;             // 2..4 спеціальності
        int start = rand() % 8;
        for (int j = 0; j < p->specCount; j++)     // підряд, тому без повторів
            strcpy(p->spec[j], SPECS[(start + j) % 8]);
        p->plan = 20 + rand() % 181;               // 20..200 місць
    }
}

/// <summary>
/// Виведення масиву структур у вигляді таблиці
/// </summary>
void printArray()
{
    char list[MAXSP * MAXS];
    line(110);
    cell("№", 3); cell("Місто", 8); cell("Інститут", 22); cell("Факультет", 22);
    cell("План", 5); cout << "Спеціальності" << endl;
    line(110);
    for (int i = 0; i < n; i++)
    {
        const University* p = univ + i;
        list[0] = '\0';
        for (int j = 0; j < p->specCount; j++)
        {
            if (j > 0) strcat(list, ", ");
            strcat(list, p->spec[j]);
        }
        cellNum(i + 1, 3); cell(p->city, 8); cell(p->institute, 22); cell(p->faculty, 22);
        cellNum(p->plan, 5); cout << list << endl;
    }
}

/// <summary>
/// Запит a: спеціальності, що містять "комп'ютерний" або "автоматизований"
/// (шукаємо корені без першої літери, щоб не залежати від регістру)
/// </summary>
void queryA()
{
    int cnt = 0;
    line(75);
    cell("№", 3); cell("Спеціальність", 30); cout << "Факультет" << endl;
    line(75);
    for (int i = 0; i < n; i++)
    {
        const University* p = univ + i;
        for (int j = 0; j < p->specCount; j++)
            if (strstr(p->spec[j], "омп'ютерн") || strstr(p->spec[j], "втоматизован"))
            {
                cellNum(++cnt, 3); cell(p->spec[j], 30); cout << p->faculty << endl;
            }
    }
    if (cnt == 0) cout << "Нічого не знайдено" << endl;
}

/// <summary>
/// Запит b: факультети й інститути із заданою спеціальністю
/// </summary>
void queryB()
{
    char name[MAXS];
    readStr("Введіть спеціальність: ", name);
    int cnt = 0;
    line(75);
    cell("№", 3); cell("Факультет", 25); cout << "Інститут" << endl;
    line(75);
    for (int i = 0; i < n; i++)
    {
        const University* p = univ + i;
        if (hasSpec(p, name))
        {
            cellNum(++cnt, 3); cell(p->faculty, 25); cout << p->institute << endl;
        }
    }
    if (cnt == 0) cout << "Нічого не знайдено" << endl;
}

/// <summary>
/// Запит c: де на задану спеціальність виділено найбільше місць
/// </summary>
void queryC()
{
    char name[MAXS];
    readStr("Введіть спеціальність: ", name);
    int max = -1;                                  // найбільший план
    for (int i = 0; i < n; i++)
    {
        const University* p = univ + i;
        if (hasSpec(p, name) && p->plan > max) max = p->plan;
    }
    if (max == -1) { cout << "Нічого не знайдено" << endl; return; }
    line(95);
    cell("Факультет", 25); cell("Інститут", 22); cell("Місто", 8); cout << "План" << endl;
    line(95);
    for (int i = 0; i < n; i++)
    {
        const University* p = univ + i;
        if (hasSpec(p, name) && p->plan == max)    // виводимо всі, якщо план однаковий
        {
            cell(p->faculty, 25); cell(p->institute, 22); cell(p->city, 8);
            cout << p->plan << endl;
        }
    }
}

/// <summary>
/// Виведення меню та виконання вибраного пункту
/// </summary>
void menu()
{
    do
    {
        cout << endl << "Меню:" << endl
            << "1 - створити масив (введення з клавіатури)" << endl
            << "2 - створити масив (випадкові дані)" << endl
            << "3 - вивести масив" << endl
            << "4 - запит a: комп'ютерні та автоматизовані спеціальності" << endl
            << "5 - запит b: факультети та інститути за спеціальністю" << endl
            << "6 - запит c: найбільший план прийому за спеціальністю" << endl
            << "0 - вихід" << endl;
        choose = readInt("Ваш вибір: ");
        if (choose >= 3 && choose <= 6 && n == 0)
        {
            cout << "Спочатку створіть масив!" << endl;
            continue;
        }
        switch (choose)
        {
        case 1: inputKeyboard(); break;
        case 2: inputRandom();   break;
        case 3: printArray();    break;
        case 4: queryA();        break;
        case 5: queryB();        break;
        case 6: queryC();        break;
        case 0: break;
        default: cout << "Невірний пункт меню!" << endl;
        }
    } while (choose != 0);
}

/// <summary>
/// main function
/// </summary>
/// <returns> function return code </returns>
int main()
{
    SetConsoleCP(65001);       // встановити кодування UTF-8 для потоку введення
    SetConsoleOutputCP(65001); // встановити кодування UTF-8 для потоку виведення
    identification();          // ідентифікація автора та постановка задачі
    menu();                    // меню дій
    system("pause");
    return 0;
}