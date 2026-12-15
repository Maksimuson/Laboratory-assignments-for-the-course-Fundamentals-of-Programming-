/*
Увести рядки з клавіатури і записати їх у текстовий файл. Визначити:
кількість рядків файла,
максимальну довжину рядка,
кількість порожніх рядків,
рядок, що починається та завершується заданими користувачем символами.
Отримані значення записати у новий текстовий файл.
*/

#include <iostream>
#include <fstream>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

using namespace std;

ifstream fin;   // Потік для читання з файлу
ofstream fout;  // Потік для запису у файл
char str[100];  // Буфер для зчитування рядка з файлу
int kolstring;  // Кількість рядків у файлі
int choose;     // Вибір користувача у меню

void identification()
{
    cout << "lab11 task 6.1: Автор Максим Шмаков, Київський національний університет імені Тараса Шевченка, кафедра ПСТ" << endl;
    cout << "Увести рядки з клавіатури і записати їх у текстовий файл. Визначити:" << endl
        << "    a. кількість рядків файла," << endl
        << "    b. максимальну довжину рядка," << endl
        << "    c. кількість порожніх рядків," << endl
        << "    d. рядок, що починається та завершується заданими користувачем символами." << endl
        << "Отримані значення записати у новий текстовий файл." << endl << endl;
}

/// <summary>
/// Зчитування рядка довільної довжини (треба звільнити через free)
/// </summary>
char* readStr(const char* msg)
{
    cout << msg;

    size_t cap = 16, len = 0;
    char* s = (char*)malloc(cap);
    if (!s) return nullptr;

    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
        if (len + 1 >= cap)
        {
            cap *= 2;
            char* new_s = (char*)realloc(s, cap);
            if (!new_s)
            {
                free(s);
                return nullptr;
            }
            s = new_s;
        }
        s[len++] = (char)c;
    }
    s[len] = '\0';
    return s;
}

/// <summary>
/// Зчитування цілого числа
/// </summary>
int readInt(const char* msg)
{
    char* s = readStr(msg);
    if (!s) return 0;
    int v = atoi(s);
    free(s);
    return v;
}

/// <summary>
/// Введення рядків з клавіатури та запис у файл
/// </summary>
void createfile(const char* filename)
{
    kolstring = 0;
    fout.open(filename, ios::out);
    if (!fout)
    {
        cout << "Помилка: не вдалося відкрити файл " << filename << endl;
        return;
    }

    bool more;
    do
    {
        char* s = readStr("Введіть рядок: ");
        if (!s)
        {
            cout << "Помилка виділення пам'яті" << endl;
            break;
        }
        fout << s << endl;
        free(s);
        kolstring++;

        char* answer = readStr("Бажаєте ввести ще один рядок? (y/n): ");
        more = (answer != nullptr) && answer[0] != 'n' && answer[0] != 'N';
        free(answer);
    } while (more);

    fout.close();
}

/// <summary>
/// Виведення вмісту файлу на екран
/// </summary>
void output(const char* filename)
{
    fin.open(filename, ios::in);
    if (!fin)
    {
        cout << "Помилка: не вдалося відкрити файл " << filename << endl;
        return;
    }

    while (fin.getline(str, 100))
        cout << str << endl;

    fin.close();
}

int utf8len(const char* s)
{
    int n = 0;
    for (; *s; s++)
        if ((*s & 0xC0) != 0x80)
            n++;
    return n;
}

/// <summary>
/// Пошук максимальної довжини рядка у файлі
/// </summary>
/// <param name="filename"></param>
void maxLength(const char* filename)
{
    fin.open(filename, ios::in);
    if (!fin)
    {
        cout << "Помилка: не вдалося відкрити файл " << filename << endl;
        return;
    }

    int maxLen = 0;
    while (fin.getline(str, 100))
    {
        int length = utf8len(str);
        if (length > maxLen)
            maxLen = length;
    }

    cout << "Максимальна довжина рядка: " << maxLen << endl;
    fin.close();
}

/// <summary>
/// Підрахунок кількості порожніх рядків у файлі
/// </summary>
/// <param name="filename"></param>
void countEmptyLines(const char* filename)
{
	fin.open(filename, ios::in);
	if (!fin)
	{
		cout << "Помилка: не вдалося відкрити файл " << filename << endl;
		return;
	}
	int emptyCount = 0;
	while (fin.getline(str, 100))
	{
		if (strlen(str) == 0)
			emptyCount++;
	}
	cout << "Кількість порожніх рядків: " << emptyCount << endl;
	fin.close();
}

/// <summary>
/// Пошук рядків, що починаються на start і закінчуються на end
/// </summary>
/// <param name="filename"></param>
/// <param name="start"></param>
/// <param name="end"></param>
void findLinesWithChars(const char* filename, const char* start, const char* end)
{
    fin.open(filename, ios::in);
    if (!fin)
    {
        cout << "Помилка: не вдалося відкрити файл " << filename << endl;
        return;
    }

    size_t ls = strlen(start), le = strlen(end);
    int cnt = 0;

    cout << "Рядки, що починаються на '" << start << "' і закінчуються на '" << end << "':" << endl;
    while (fin.getline(str, 100))
    {
        size_t len = strlen(str);
        if (ls > 0 && le > 0 && len >= ls && len >= le
            && strncmp(str, start, ls) == 0
            && strcmp(str + len - le, end) == 0)
        {
            cout << str << endl;
            cnt++;
        }
    }
    if (cnt == 0)
        cout << "Нічого не знайдено" << endl;

    fin.close();
}

/// <summary>
/// Меню дій
/// </summary>
void menu()
{
    const char* filename = "input.txt";
    do
    {
        cout << endl << "Меню:" << endl
            << "1 - створити файл (введення рядків з клавіатури)" << endl
            << "2 - вивести вміст файлу" << endl
            << "3 - кількість рядків файлу" << endl
            << "4 - максимальна довжина рядка" << endl
            << "5 - кількість порожніх рядків" << endl
            << "6 - рядки, що починаються та закінчуються заданими символами" << endl
            << "0 - вихід" << endl;
        choose = readInt("Ваш вибір: ");
        if (choose >= 2 && choose <= 6 && kolstring == 0)
        {
            cout << "Спочатку створіть файл!" << endl;
            continue;
        }
        switch (choose)
        {
        case 1: createfile(filename); break;
        case 2: output(filename); break;
        case 3: cout << "Кількість рядків: " << kolstring << endl; break;
        case 4: maxLength(filename); break;
        case 5: countEmptyLines(filename); break;
        case 6:
        {
            char* start = readStr("Початковий символ: ");
            char* end = readStr("Кінцевий символ: ");
            if (start && end)
                findLinesWithChars(filename, start, end);
            free(start);
            free(end);
            break;
        }
        case 0: break;
        default: cout << "Невірний пункт меню!" << endl;
        }
    } while (choose != 0);
}


/// <summary>
/// Точка входу в програму
/// </summary>
int main()
{
    SetConsoleCP(65001);       // встановити кодування UTF-8 для потоку введення
    SetConsoleOutputCP(65001); // встановити кодування UTF-8 для потоку виведення
    identification();          // ідентифікація автора та постановка задачі
    menu();                    // меню дій
    system("pause");
    return 0;
}