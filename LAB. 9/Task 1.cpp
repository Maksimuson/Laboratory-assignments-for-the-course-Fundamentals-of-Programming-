#define _CRT_SECURE_NO_WARNINGS // вимкнути помилку C4996 для strcpy, strncpy, strcat
// Завдання 6.1. Використання базових операцій обробки рядків на основі бібліотеки string.h
//  Увести з клавіатури рядок символів, включаючи розділові символи (пробіли, коми та крапки).
//  Передбачити меню для виконання таких дій:
//   1) виділити слова в рядку та підрахувати їх кількість
//      (слова - це лексеми, які не містять всередині розділових символів);
//   2) кожне друге слово розбити на склади, враховуючи голосні та приголосні літери;
//   3) видалити з рядка односкладові слова та замінити двоскладові слова на рядок "...".
//  Вивести на екран масив слів, їх кількість, слова, розбиті на склади, та перетворений рядок.
//  Заборонено використовувати STL, методи класу string, ітератори.
//  Дозволено функції заголовних файлів string.h, ctype.h, stdlib.h

#include <iostream> // бібліотека потокового введення/виведення
#include <cstring>  // strlen, strcpy, strncpy, strcat, strncmp
#include <cctype>   // isspace, ispunct
#include <cstdlib>  // system
#include <windows.h>
using namespace std;

const int MAXLEN = 500; // максимальна довжина рядка (у байтах)
const int MAXW = 100;   // максимальна кількість слів
const int MAXWL = 50;   // максимальна довжина слова (у байтах)
const int NV = 22;      // кількість голосних літер у списку
const int NS = 4;       // кількість символів, що не утворюють склад (ь, апостроф)

char str[MAXLEN];       // початковий рядок
char words[MAXW][MAXWL];// масив слів
int wordCount;          // кількість слів
bool extracted;         // ознака того, що слова вже виділено
int choose;             // пункт меню

// голосні літери (українські та латинські, малі й великі)
const char* VOWELS[NV] = { "а", "е", "є", "и", "і", "ї", "о", "у", "ю", "я",
                           "А", "Е", "Є", "И", "І", "Ї", "О", "У", "Ю", "Я",
                           "a", "e" };
const char* VOWELS_LAT = "aeiouyAEIOUY"; // латинські голосні
// символи, які не утворюють склад: м'який знак та апострофи
const char* SIGNS[NS] = { "ь", "Ь", "'", "’" };

/// <summary>
/// Ідентифікація автора та постановка задачі
/// </summary>
void identification()
{
    cout << "lab9 task 1: Автор Максим Шмаков, Київський національний університет імені Тараса Шевченка, кафедра ПСТ" << endl;
    cout << "Увести рядок символів. Виділити слова та підрахувати їх кількість," << endl
        << "розбити кожне друге слово на склади," << endl
        << "видалити односкладові слова та замінити двоскладові на \"...\"." << endl << endl;
}

/// <summary>
/// Визначає довжину (у байтах) символу в кодуванні UTF-8
/// </summary>
/// <param name="p"> вказівник на перший байт символу </param>
/// <returns> кількість байтів символу </returns>
int charLen(const char* p)
{
    unsigned char c = (unsigned char)*p;
    if (c < 0x80) return 1;
    if (c >= 0xF0) return 4;
    if (c >= 0xE0) return 3;
    if (c >= 0xC0) return 2;
    return 1;
}

/// <summary>
/// Перевіряє, чи є символ голосною літерою
/// </summary>
bool isVowel(const char* p)
{
    int len = charLen(p);
    if (len == 1)
        return *p != '\0' && strchr(VOWELS_LAT, *p) != NULL;
    for (int i = 0; i < NV; i++)
        if ((int)strlen(VOWELS[i]) == len && strncmp(p, VOWELS[i], len) == 0)
            return true;
    return false;
}

/// <summary>
/// Перевіряє, чи є символ м'яким знаком або апострофом
/// </summary>
bool isSign(const char* p)
{
    int len = charLen(p);
    for (int i = 0; i < NS; i++)
        if ((int)strlen(SIGNS[i]) == len && strncmp(p, SIGNS[i], len) == 0)
            return true;
    return false;
}

/// <summary>
/// Перевіряє, чи є байт розділовим символом (пробіл, кома, крапка тощо).
/// Апостроф вважається частиною слова
/// </summary>
bool isDelimiter(char c)
{
    unsigned char uc = (unsigned char)c;
    if (uc >= 0x80) return false;      // частина багатобайтової літери
    if (c == '\'') return false;       // апостроф усередині слова
    return isspace(uc) || ispunct(uc);
}

/// <summary>
/// Введення початкового рядка
/// </summary>
void input()
{
    cout << "Введіть рядок символів (до " << MAXLEN - 1 << " символів):" << endl;
    cin.getline(str, MAXLEN);
    cout << "=============================================" << endl;
}

/// <summary>
/// Виділення слів із рядка в масив слів
/// </summary>
void extractWords()
{
    wordCount = 0;
    int i = 0;
    int len = (int)strlen(str);
    while (i < len && wordCount < MAXW)
    {
        while (i < len && isDelimiter(str[i]))
            i++;                                 // пропустити розділові символи
        if (i >= len) break;
        int start = i;
        while (i < len && !isDelimiter(str[i]))
            i++;                                 // кінець слова
        int wl = i - start;
        if (wl > MAXWL - 1) wl = MAXWL - 1;
        strncpy(words[wordCount], str + start, wl);
        words[wordCount][wl] = '\0';
        wordCount++;
    }
    extracted = true;
}

/// <summary>
/// Підрахунок кількості складів у слові (кількість голосних літер)
/// </summary>
int countSyllables(const char* w)
{
    int cnt = 0;
    int i = 0;
    int len = (int)strlen(w);
    while (i < len)
    {
        if (isVowel(w + i)) cnt++;
        i += charLen(w + i);
    }
    return cnt;
}

/// <summary>
/// Розбиває слово на склади та записує результат через дефіс
/// </summary>
/// <param name="w"> вхідне слово </param>
/// <param name="out"> результат, наприклад: по-е-зі-я </param>
void splitSyllables(const char* w, char* out)
{
    int pos[MAXWL + 1];     // початок кожного символу у слові
    bool vow[MAXWL];        // ознака голосної
    bool brk[MAXWL + 1];    // ознака межі складу перед символом
    int cnt = 0;
    int len = (int)strlen(w);
    int i = 0;
    while (i < len)
    {
        pos[cnt++] = i;
        i += charLen(w + i);
    }
    pos[cnt] = len;
    for (int k = 0; k <= cnt; k++) brk[k] = false;
    for (int k = 0; k < cnt; k++) vow[k] = isVowel(w + pos[k]);

    int prev = -1;                          // індекс попередньої голосної
    for (int k = 0; k < cnt; k++)
    {
        if (!vow[k]) continue;
        if (prev != -1)
        {
            int a = prev + 1;               // початок групи приголосних
            int cons = 0;                   // кількість приголосних у групі
            for (int j = a; j < k; j++)
                if (!isSign(w + pos[j])) cons++;
            int b;                          // позиція межі складу
            if (a == k)
                b = k;                      // дві голосні підряд: по-е-зія
            else if (cons <= 1)
                b = a;                      // один приголосний переходить до наступного складу
            else
            {
                b = a + 1;                  // перший приголосний залишається у попередньому складі
                while (b < k && isSign(w + pos[b])) b++; // ь та апостроф лишаються з ним
            }
            brk[b] = true;
        }
        prev = k;
    }

    out[0] = '\0';
    int o = 0;
    for (int k = 0; k < cnt; k++)
    {
        if (brk[k]) out[o++] = '-';
        for (int t = pos[k]; t < pos[k + 1]; t++)
            out[o++] = w[t];
    }
    out[o] = '\0';
}

/// <summary>
/// Пункт 1: виведення масиву слів та їх кількості
/// </summary>
void printWords()
{
    if (!extracted) extractWords();
    cout << "Масив слів:" << endl;
    for (int i = 0; i < wordCount; i++)
        cout << "  words[" << i << "] = " << words[i] << endl;
    cout << "Кількість слів: " << wordCount << endl;
}

/// <summary>
/// Пункт 2: розбиття кожного другого слова на склади
/// </summary>
void printSyllables()
{
    if (!extracted) extractWords();
    char buf[2 * MAXWL];
    cout << "Кожне друге слово, розбите на склади:" << endl;
    for (int i = 1; i < wordCount; i += 2)
    {
        splitSyllables(words[i], buf);
        cout << "  " << i + 1 << ") " << words[i] << " -> " << buf << endl;
    }
    if (wordCount < 2)
        cout << "  (у рядку менше двох слів)" << endl;
}

/// <summary>
/// Пункт 3: видалення односкладових слів та заміна двоскладових на "..."
/// </summary>
void transformString()
{
    char res[2 * MAXLEN];               // перетворений рядок
    int r = 0;
    int i = 0;
    int len = (int)strlen(str);
    while (i < len)
    {
        if (isDelimiter(str[i]))
        {
            res[r++] = str[i++];        // розділовий символ копіюється без змін
            continue;
        }
        int start = i;
        while (i < len && !isDelimiter(str[i]))
            i++;
        char w[MAXWL];
        int wl = i - start;
        if (wl > MAXWL - 1) wl = MAXWL - 1;
        strncpy(w, str + start, wl);
        w[wl] = '\0';
        int syl = countSyllables(w);
        if (syl == 1)
        {
            // слово видаляється; зайвий пропуск після нього теж пропускаємо
            if (i < len && str[i] == ' ' && (r == 0 || res[r - 1] == ' '))
                i++;
        }
        else if (syl == 2)
        {
            res[r] = '\0';
            strcat(res, "...");
            r += 3;
        }
        else
        {
            for (int t = start; t < i; t++)
                res[r++] = str[t];      // слово залишається без змін
        }
    }
    res[r] = '\0';
    cout << "Перетворений рядок:" << endl << res << endl;
}

/// <summary>
/// Виведення меню та зчитування вибору
/// </summary>
void menu()
{
    do
    {
        cout << endl << "Меню:" << endl
            << "1 - виділити слова та підрахувати їх кількість" << endl
            << "2 - розбити кожне друге слово на склади" << endl
            << "3 - видалити односкладові слова, двоскладові замінити на \"...\"" << endl
            << "0 - вихід" << endl;
        cin >> choose;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            choose = -1;
        }
        switch (choose)
        {
        case 1: printWords();      break;
        case 2: printSyllables();  break;
        case 3: transformString(); break;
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
    input();                   // введення рядка
    menu();                    // меню дій
    system("pause");
    return 0;
}