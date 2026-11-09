#define _CRT_SECURE_NO_WARNINGS // вимкнути помилку C4996 для strcpy, strncpy, strcat
// Завдання 6.2. Обробка текстів, поданих масивами рядків
//  Увести з клавіатури текст з n рядків символів. Увести тематику тексту у вигляді окремого речення.
//  Визначити в тексті ключові слова, які відповідають заданій тематиці.
//  Слова - це лексеми, які не містять всередині розділових символів.
//  Для пошуку ключових слів використано спрощений частотний алгоритм (TF) з порівнянням основ слів за префіксом.
//  На основі ключових слів згенерувати акроніми (слова з перших букв ключових слів).
//  Порахувати кількість акронімів та вибрати найкращий.
//  Критерій найкращого акроніму: найбільша сумарна вага використаних ключових слів,
//  а за рівності - краща вимовність (більше чергувань голосних і приголосних).
//  Заборонено використовувати STL, методи класу string, ітератори, контейнери.
//  Дозволено функції заголовних файлів string.h, ctype.h, stdlib.h

#include <iostream> // бібліотека потокового введення/виведення
#include <cstring>  // strlen, strcpy, strncpy, strcmp, strcat, strchr
#include <cctype>   // isspace, ispunct, tolower, toupper
#include <cstdlib>  // system
#include <windows.h>
using namespace std;

const int MAXN = 50;    // максимальна кількість рядків тексту
const int MAXL = 300;   // максимальна довжина рядка (у байтах)
const int MAXU = 300;   // максимальна кількість унікальних слів
const int MAXT = 30;    // максимальна кількість слів у тематиці
const int MAXWL = 40;   // максимальна довжина слова (у байтах)
const int MAXK = 10;    // максимальна кількість ключових слів
const int MINLEN = 4;   // мінімальна довжина ключового слова (у літерах)
const int MINPREF = 4;  // мінімальна довжина спільного префікса для збігу з тематикою
const int MERGEPREF = 5; // мінімальний спільний префікс для об'єднання форм слова
const int MAXA = 1100;  // максимальна кількість акронімів (2^MAXK)
const int MAXAL = 4 * MAXK + 1; // довжина буфера акроніма
const char* VOWELS = "аеєиіїоуюяaeiouy"; // голосні літери (малі)

int n;                         // кількість рядків тексту
char text[MAXN][MAXL];         // текст
char theme[MAXL];              // тематика тексту
char uw[MAXU][MAXWL];          // унікальні слова тексту
int freq[MAXU];                // частота кожного слова
int weight[MAXU];              // вага слова
int uc;                        // кількість унікальних слів
char tw[MAXT][MAXWL];          // слова тематики
int tc;                        // кількість слів тематики
char kw[MAXK][MAXWL];          // ключові слова
int kwWeight[MAXK];            // ваги ключових слів
int kc;                        // кількість ключових слів
char acr[MAXA][MAXAL];         // масив акронімів (малими літерами)
int acrScore[MAXA];            // оцінки акронімів
int ac;                        // кількість акронімів

/// <summary>
/// Ідентифікація автора та постановка задачі
/// </summary>
void identification()
{
    cout << "lab9 task 2: Автор Максим Шмаков, Київський національний університет імені Тараса Шевченка, кафедра ПСТ" << endl;
    cout << "Увести текст з n рядків та тематику. Знайти ключові слова," << endl
        << "згенерувати акроніми, порахувати їх кількість та вибрати найкращий." << endl << endl;
}

/// <summary>
/// Довжина (у байтах) символу в кодуванні UTF-8
/// </summary>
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
/// Перевіряє, чи є байт розділовим символом (апостроф вважається частиною слова)
/// </summary>
bool isDelimiter(char c)
{
    unsigned char uc2 = (unsigned char)c;
    if (uc2 >= 0x80) return false;
    if (c == '\'') return false;
    return isspace(uc2) || ispunct(uc2);
}

/// <summary>
/// Перетворює літеру (латиницю або кирилицю) на малу
/// </summary>
void lowerChar(char* p)
{
    int len = charLen(p);
    if (len == 1) { *p = (char)tolower((unsigned char)*p); return; }
    if (len != 2) return;
    unsigned char a = (unsigned char)p[0], b = (unsigned char)p[1];
    if (a == 0xD0)
    {
        if (b >= 0x90 && b <= 0x9F) b += 0x20;                 // А-П -> а-п
        else if (b >= 0xA0 && b <= 0xAF) { a = 0xD1; b -= 0x20; } // Р-Я -> р-я
        else if (b == 0x84) { a = 0xD1; b = 0x94; }            // Є -> є
        else if (b == 0x86) { a = 0xD1; b = 0x96; }            // І -> і
        else if (b == 0x87) { a = 0xD1; b = 0x97; }            // Ї -> ї
        else if (b == 0x81) { a = 0xD1; b = 0x91; }            // Ё -> ё
    }
    else if (a == 0xD2 && b == 0x90) b = 0x91;                 // Ґ -> ґ
    p[0] = (char)a; p[1] = (char)b;
}

/// <summary>
/// Перетворює літеру (латиницю або кирилицю) на велику
/// </summary>
void upperChar(char* p)
{
    int len = charLen(p);
    if (len == 1) { *p = (char)toupper((unsigned char)*p); return; }
    if (len != 2) return;
    unsigned char a = (unsigned char)p[0], b = (unsigned char)p[1];
    if (a == 0xD0)
    {
        if (b >= 0xB0 && b <= 0xBF) b -= 0x20;                 // а-п -> А-П
    }
    else if (a == 0xD1)
    {
        if (b >= 0x80 && b <= 0x8F) { a = 0xD0; b += 0x20; }   // р-я -> Р-Я
        else if (b == 0x94) { a = 0xD0; b = 0x84; }            // є -> Є
        else if (b == 0x96) { a = 0xD0; b = 0x86; }            // і -> І
        else if (b == 0x97) { a = 0xD0; b = 0x87; }            // ї -> Ї
        else if (b == 0x91) { a = 0xD0; b = 0x81; }            // ё -> Ё
    }
    else if (a == 0xD2 && b == 0x91) b = 0x90;                 // ґ -> Ґ
    p[0] = (char)a; p[1] = (char)b;
}

/// <summary>
/// Перетворює увесь рядок на малі літери
/// </summary>
void lowerStr(char* s)
{
    int i = 0;
    while (s[i] != '\0')
    {
        int l = charLen(s + i);
        lowerChar(s + i);
        i += l;
    }
}

/// <summary>
/// Кількість літер (символів) у слові
/// </summary>
int countChars(const char* s)
{
    int cnt = 0, i = 0;
    while (s[i] != '\0') { i += charLen(s + i); cnt++; }
    return cnt;
}

/// <summary>
/// Довжина спільного префікса двох слів (у літерах)
/// </summary>
int commonPrefix(const char* a, const char* b)
{
    int cnt = 0, i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        int l = charLen(a + i);
        if (l != charLen(b + i) || strncmp(a + i, b + i, l) != 0) break;
        i += l;
        cnt++;
    }
    return cnt;
}

/// <summary>
/// Перевіряє, чи є літера (мала) голосною
/// </summary>
bool isVowel(const char* p)
{
    int l = charLen(p);
    char buf[5];
    strncpy(buf, p, l);
    buf[l] = '\0';
    if (l == 1) return strchr(VOWELS, buf[0]) != NULL;
    int i = 0, vl = (int)strlen(VOWELS);
    while (i < vl)
    {
        int ll = charLen(VOWELS + i);
        if (ll == l && strncmp(VOWELS + i, buf, l) == 0) return true;
        i += ll;
    }
    return false;
}

/// <summary>
/// Введення тексту та тематики
/// </summary>
void input()
{
    do
    {
        cout << "Введіть кількість рядків тексту (від 1 до " << MAXN << "):" << endl;
        cin >> n;
    } while (n < 1 || n > MAXN);
    cin.ignore(10000, '\n');
    cout << "Введіть " << n << " рядків тексту:" << endl;
    for (int i = 0; i < n; i++)
        cin.getline(text[i], MAXL);
    cout << "Введіть тематику тексту (одне речення):" << endl;
    cin.getline(theme, MAXL);
    cout << "=============================================" << endl;
}

/// <summary>
/// Розбиває рядок на слова, переводить їх у малі літери.
/// Якщо addToText = true, слова додаються у словник тексту з підрахунком частоти,
/// інакше - у масив слів тематики
/// </summary>
void tokenize(const char* line, bool addToText)
{
    int i = 0, len = (int)strlen(line);
    while (i < len)
    {
        while (i < len && isDelimiter(line[i])) i++;
        if (i >= len) break;
        int start = i;
        while (i < len && !isDelimiter(line[i])) i++;
        char w[MAXWL];
        int wl = i - start;
        if (wl > MAXWL - 1) wl = MAXWL - 1;
        strncpy(w, line + start, wl);
        w[wl] = '\0';
        lowerStr(w);
        if (addToText)
        {
            int f = -1;
            for (int j = 0; j < uc; j++)
                if (strcmp(uw[j], w) == 0) { f = j; break; }
            if (f == -1 && uc < MAXU)
            {
                strcpy(uw[uc], w);
                freq[uc] = 0;
                f = uc++;
            }
            if (f != -1) freq[f]++;
        }
        else if (tc < MAXT)
            strcpy(tw[tc++], w);
    }
}

/// <summary>
/// Пошук ключових слів: вага слова = частота + 3, якщо слово збігається з тематикою
/// (спільний префікс не менше MINPREF літер). Ключовим може бути слово довжиною
/// не менше MINLEN літер, яке збігається з тематикою або повторюється не менше двох разів.
/// Береться не більше MAXK слів з найбільшою вагою, порядок - за першою появою в тексті
/// </summary>
void findKeywords()
{
    uc = 0; tc = 0; kc = 0;
    for (int i = 0; i < n; i++)
        tokenize(text[i], true);
    tokenize(theme, false);

    // об'єднання форм одного слова: спільний префікс не менше MERGEPREF літер
    for (int i = 0; i < uc; i++)
        if (freq[i] > 0)
            for (int j = i + 1; j < uc; j++)
                if (freq[j] > 0 && countChars(uw[i]) >= MERGEPREF &&
                    countChars(uw[j]) >= MERGEPREF && commonPrefix(uw[i], uw[j]) >= MERGEPREF)
                {
                    freq[i] += freq[j];
                    freq[j] = 0;
                }

    bool cand[MAXU];
    bool chosen[MAXU];
    for (int i = 0; i < uc; i++)
    {
        bool match = false;
        for (int j = 0; j < tc; j++)
            if (commonPrefix(uw[i], tw[j]) >= MINPREF) { match = true; break; }
        weight[i] = freq[i] + (match ? 3 : 0);
        cand[i] = freq[i] > 0 && countChars(uw[i]) >= MINLEN && (match || freq[i] >= 2);
        chosen[i] = false;
    }
    for (int t = 0; t < MAXK; t++)
    {
        int best = -1;
        for (int i = 0; i < uc; i++)
            if (cand[i] && !chosen[i] && (best == -1 || weight[i] > weight[best]))
                best = i;
        if (best == -1) break;
        chosen[best] = true;
    }
    for (int i = 0; i < uc; i++)
        if (chosen[i])
        {
            strcpy(kw[kc], uw[i]);
            kwWeight[kc] = weight[i];
            kc++;
        }
}

/// <summary>
/// Перевіряє вимовність акроніма: є голосна, не більше двох голосних
/// чи двох приголосних підряд
/// </summary>
bool pronounceable(const char* a)
{
    int i = 0, vRun = 0, cRun = 0;
    bool hasV = false;
    while (a[i] != '\0')
    {
        if (isVowel(a + i)) { vRun++; cRun = 0; hasV = true; }
        else { cRun++; vRun = 0; }
        if (vRun > 2 || cRun > 2) return false;
        i += charLen(a + i);
    }
    return hasV;
}

/// <summary>
/// Кількість чергувань голосна/приголосна в акронімі
/// </summary>
int alternations(const char* a)
{
    int i = 0, cnt = 0, prev = -1;
    while (a[i] != '\0')
    {
        int v = isVowel(a + i) ? 1 : 0;
        if (prev != -1 && v != prev) cnt++;
        prev = v;
        i += charLen(a + i);
    }
    return cnt;
}

/// <summary>
/// Генерація акронімів: перебір усіх підмножин ключових слів (не менше трьох слів,
/// порядок збережено), з перших літер слів формується акронім
/// </summary>
void generateAcronyms()
{
    ac = 0;
    for (int mask = 1; mask < (1 << kc); mask++)
    {
        char cur[MAXAL];
        cur[0] = '\0';
        int used = 0, sum = 0, pos = 0;
        for (int j = 0; j < kc; j++)
            if (mask & (1 << j))
            {
                int l = charLen(kw[j]);
                strncpy(cur + pos, kw[j], l);
                pos += l;
                cur[pos] = '\0';
                used++;
                sum += kwWeight[j];
            }
        if (used < 3) continue;
        bool dup = false;
        for (int j = 0; j < ac; j++)
            if (strcmp(acr[j], cur) == 0) { dup = true; break; }
        if (dup || ac >= MAXA) continue;
        strcpy(acr[ac], cur);
        acrScore[ac] = sum * 10 + alternations(cur);   // критерій вибору
        ac++;
    }
}

/// <summary>
/// Виводить слово великими літерами
/// </summary>
void printUpper(const char* s)
{
    char buf[MAXAL];
    strcpy(buf, s);
    int i = 0;
    while (buf[i] != '\0')
    {
        int l = charLen(buf + i);
        upperChar(buf + i);
        i += l;
    }
    cout << buf;
}

/// <summary>
/// Виведення результатів
/// </summary>
void printResult()
{
    cout << "Тематика: " << theme << endl;
    cout << "Ключові слова (" << kc << "):" << endl;
    for (int i = 0; i < kc; i++)
        cout << "  " << kw[i] << " (вага " << kwWeight[i] << ")" << endl;
    if (kc < 3)
    {
        cout << "Ключових слів замало для генерації акронімів (потрібно не менше 3)." << endl;
        return;
    }
    cout << "Акроніми: ";
    for (int i = 0; i < ac; i++)
    {
        printUpper(acr[i]);
        cout << (i + 1 < ac ? ", " : "");
    }
    cout << endl << "Кількість акронімів: " << ac << endl;
    if (ac == 0)
    {
        cout << "Акронімів не знайдено." << endl;
        return;
    }
    int best = 0;
    for (int i = 1; i < ac; i++)
        if (acrScore[i] > acrScore[best] ||
            (acrScore[i] == acrScore[best] && strlen(acr[i]) > strlen(acr[best])))
            best = i;
    cout << "Найкращий акронім: ";
    printUpper(acr[best]);
    cout << " (оцінка " << acrScore[best] << ")" << endl;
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
    input();                   // введення тексту та тематики
    findKeywords();            // пошук ключових слів
    generateAcronyms();        // генерація акронімів
    printResult();             // виведення результатів
    system("pause");
    return 0;
}

/*
ПРИКЛАД ВВОДУ
3
Система збору метрик збирає метрики сервера. Метрики зберігаються у базі.
Сервер надсилає дані сервісу моніторингу. Система моніторингу аналізує дані.
Моніторинг і метрики допомагають системі.
Моніторинг системи збору метрик
*/