#define _CRT_SECURE_NO_WARNINGS // вимкнути помилку C4996 для strcpy, fopen, sprintf
/*
6.2. Створити масив структур. Кожна структура складається з таких елементів:
факультет, курс, група, прізвища студентів, екзаменаційні оцінки.
Створений масив структур записати до бінарного файла. Виконати операції з бінарним файлом:
 1. доповнити бінарний файл новими записами,
 2. замінити вибраний користувачем запис в бінарному файлі на новий,
 3. видалити з бінарного файлу вибраний користувачем запис.
Здійснити пошук в бінарному файлі та вивести у вигляді таблиць:
 1. прізвища студентів, групу і факультет, де середній бал студентів "добре";
 2. вилучити прізвища студентів першого курсу, які мають три двійки;
 3. відсортувати назви факультетів за умови зростання успішності студентів.
Результати запитів записати до нового бінарного файлу і вивести на екран.
*/

#include <iostream>
#include <fstream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

using namespace std;

const int MAXN = 20;   // максимальна кількість записів у масиві
const int MAXST = 5;   // максимальна кількість студентів у групі
const int EXAMS = 5;   // кількість екзаменів
const int MAXS = 64;   // максимальна довжина рядка (у байтах)
const int MAXF = 50;   // максимальна кількість різних факультетів

const char* DATA_FILE = "groups.bin";   // основний бінарний файл
const char* TEMP_FILE = "temp.bin";     // тимчасовий файл
const char* RES1_FILE = "query1.bin";   // результати запиту 1
const char* RES2_FILE = "query2.bin";   // результати запиту 2
const char* RES3_FILE = "query3.bin";   // результати запиту 3

/// <summary>
/// Дані про студента
/// </summary>
struct Student
{
    char surname[MAXS];     // прізвище
    int marks[EXAMS];       // екзаменаційні оцінки
};

/// <summary>
/// Дані про групу
/// </summary>
struct Group
{
    char faculty[MAXS];     // факультет
    int course;             // курс
    char group[MAXS];       // група
    int studCount;          // кількість студентів
    Student st[MAXST];      // студенти
};

/// <summary>
/// Рядок результату запиту
/// </summary>
struct Result
{
    char surname[MAXS];     // прізвище (для запитів 1, 2)
    char group[MAXS];       // група (для запитів 1, 2)
    char faculty[MAXS];     // факультет
    double avg;             // середній бал
};

Group arr[MAXN];            // масив структур
int n;                      // кількість записів у масиві
int choose;                 // пункт меню

// дані для генерації випадкових записів
const char* FACS[4] = { "Факультет ІТ", "Факультет кібернетики", "Факультет економіки", "Факультет права" };
const char* GRPS[3] = { "ПС", "КН", "ЕК" };
const char* SURNAMES[10] = { "Шевченко", "Коваленко", "Бондаренко", "Ткаченко", "Мельник",
                             "Кравченко", "Олійник", "Шевчук", "Поліщук", "Лисенко" };

/// <summary>
/// Ідентифікація автора та постановка задачі
/// </summary>
void identification()
{
    cout << "lab11 task 6.2: Автор Максим Шмаков, Київський національний університет імені Тараса Шевченка, кафедра ПСТ" << endl;
    cout << "Створити масив структур (факультет, курс, група, студенти, оцінки) і записати його до бінарного файлу." << endl
        << "Доповнення, заміна та видалення записів у бінарному файлі." << endl
        << "Запити: студенти із середнім балом \"добре\"," << endl
        << "студенти першого курсу з трьома двійками," << endl
        << "факультети за зростанням успішності." << endl << endl;
}

/// <summary>
/// Безпечне копіювання рядка (завжди з '\0' в кінці)
/// </summary>
void copyStr(char* dst, const char* src)
{
    strncpy(dst, src, MAXS - 1);
    dst[MAXS - 1] = '\0';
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
/// Виведення дробового числа з двома знаками після коми
/// </summary>
void printDbl(double v)
{
    int x = (int)(v * 100 + 0.5);
    cout << x / 100 << '.' << x % 100 / 10 << x % 10;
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
    if (cin.fail()) { cin.clear(); cin.ignore(10000, '\n'); }
    return atoi(buf);
}

/// <summary>
/// Зчитування рядка
/// </summary>
void readStr(const char* msg, char* s)
{
    cout << msg;
    cin.getline(s, MAXS);
    if (cin.fail()) { cin.clear(); cin.ignore(10000, '\n'); }
}

/// <summary>
/// Середній бал студента
/// </summary>
double avgStud(const Student* s)
{
    int sum = 0;
    for (int i = 0; i < EXAMS; i++) sum += s->marks[i];
    return (double)sum / EXAMS;
}

/// <summary>
/// Кількість двійок у студента
/// </summary>
int countTwos(const Student* s)
{
    int c = 0;
    for (int i = 0; i < EXAMS; i++)
        if (s->marks[i] == 2) c++;
    return c;
}

/// <summary>
/// Введення одного запису з клавіатури
/// </summary>
void inputRecord(Group* g)
{
    memset(g, 0, sizeof(Group));
    readStr("Факультет: ", g->faculty);
    do g->course = readInt("Курс (1-6): ");
    while (g->course < 1 || g->course > 6);
    readStr("Група: ", g->group);
    g->studCount = readInt("Кількість студентів (1-5): ");
    if (g->studCount < 1) g->studCount = 1;
    if (g->studCount > MAXST) g->studCount = MAXST;
    for (int i = 0; i < g->studCount; i++)
    {
        Student* s = g->st + i;
        readStr("  Прізвище: ", s->surname);
        for (int j = 0; j < EXAMS; j++)
        {
            int m;
            do m = readInt("    Екзаменаційна оцінка (2-5): ");
            while (m < 2 || m > 5);
            s->marks[j] = m;
        }
    }
}

/// <summary>
/// Заповнення одного запису випадковими даними
/// </summary>
void randomRecord(Group* g)
{
    memset(g, 0, sizeof(Group));
    copyStr(g->faculty, FACS[rand() % 4]);
    g->course = 1 + rand() % 4;
    sprintf(g->group, "%s-%d%d", GRPS[rand() % 3], g->course, 1 + rand() % 3);
    g->studCount = 2 + rand() % 4;                  // 2..5 студентів
    int start = rand() % 10;
    for (int j = 0; j < g->studCount; j++)          // підряд, тому без повторів
    {
        copyStr(g->st[j].surname, SURNAMES[(start + j) % 10]);
        for (int k = 0; k < EXAMS; k++)
            g->st[j].marks[k] = 2 + rand() % 4;     // оцінки 2..5
    }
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
        cout << "--- Запис " << i + 1 << " ---" << endl;
        inputRecord(arr + i);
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
        randomRecord(arr + i);
    cout << "Масив створено" << endl;
}

/// <summary>
/// Виведення шапки таблиці записів
/// </summary>
void printHeader()
{
    line(80);
    cell("№", 3); cell("Факультет", 22); cell("Курс", 4); cell("Група", 8); cell("Прізвище", 14);
    cout << "Оцінки" << endl;
    line(80);
}

/// <summary>
/// Виведення одного запису у вигляді рядків таблиці (по рядку на студента)
/// </summary>
void printRecord(const Group* g, int num)
{
    for (int j = 0; j < g->studCount; j++)
    {
        const Student* s = g->st + j;
        cellNum(num, 3); cell(g->faculty, 22); cellNum(g->course, 4); cell(g->group, 8);
        cell(s->surname, 14);
        for (int k = 0; k < EXAMS; k++) cout << s->marks[k] << ' ';
        cout << endl;
    }
}

// ---------------- Робота з основним бінарним файлом ----------------

/// <summary>
/// Кількість записів у бінарному файлі (0, якщо файлу немає)
/// </summary>
int fileCount()
{
    ifstream f(DATA_FILE, ios::binary | ios::ate);
    if (!f) return 0;
    streamoff size = f.tellg();
    return (int)(size / (streamoff)sizeof(Group));
}

/// <summary>
/// Запис масиву структур до бінарного файлу
/// </summary>
void writeArray()
{
    ofstream f(DATA_FILE, ios::binary | ios::out);
    if (!f)
    {
        cout << "Помилка: не вдалося створити файл " << DATA_FILE << endl;
        return;
    }
    for (int i = 0; i < n; i++)
        f.write((const char*)(arr + i), sizeof(Group));
    f.close();
    cout << "Записано " << n << " записів до файлу " << DATA_FILE << endl;
}

/// <summary>
/// Виведення вмісту бінарного файлу у вигляді таблиці
/// </summary>
void printFile()
{
    ifstream f(DATA_FILE, ios::binary | ios::in);
    if (!f)
    {
        cout << "Помилка: не вдалося відкрити файл " << DATA_FILE << endl;
        return;
    }
    Group g;
    int i = 0;
    printHeader();
    while (f.read((char*)&g, sizeof(Group)))
        printRecord(&g, ++i);
    f.close();
}

/// <summary>
/// Додавання нових записів у кінець бінарного файлу
/// </summary>
void appendRecords()
{
    int k = readInt("Скільки записів додати: ");
    if (k < 1) { cout << "Невірна кількість!" << endl; return; }
    ofstream f(DATA_FILE, ios::binary | ios::app);
    if (!f)
    {
        cout << "Помилка: не вдалося відкрити файл " << DATA_FILE << endl;
        return;
    }
    for (int i = 0; i < k; i++)
    {
        Group g;
        cout << "--- Новий запис " << i + 1 << " ---" << endl;
        inputRecord(&g);
        f.write((const char*)&g, sizeof(Group));
    }
    f.close();
}

/// <summary>
/// Заміна вибраного запису у бінарному файлі
/// </summary>
void replaceRecord()
{
    int cnt = fileCount();
    int k = readInt("Номер запису для заміни: ");
    if (k < 1 || k > cnt) { cout << "Запису з таким номером немає!" << endl; return; }

    Group g;
    cout << "--- Нові значення запису " << k << " ---" << endl;
    inputRecord(&g);

    fstream f(DATA_FILE, ios::binary | ios::in | ios::out);
    if (!f)
    {
        cout << "Помилка: не вдалося відкрити файл " << DATA_FILE << endl;
        return;
    }
    f.seekp((streamoff)(k - 1) * (streamoff)sizeof(Group));
    f.write((const char*)&g, sizeof(Group));
    f.close();
    cout << "Запис " << k << " замінено" << endl;
}

// ---------------- Видалення та результати запитів ----------------

/// <summary>
/// Видалення вибраного запису з бінарного файлу (через тимчасовий файл)
/// </summary>
void deleteRecord()
{
    int cnt = fileCount();
    int k = readInt("Номер запису для видалення: ");
    if (k < 1 || k > cnt) { cout << "Запису з таким номером немає!" << endl; return; }

    FILE* in = fopen(DATA_FILE, "rb");
    FILE* out = fopen(TEMP_FILE, "wb");
    if (!in || !out)
    {
        cout << "Помилка відкриття файлу!" << endl;
        if (in) fclose(in);
        if (out) fclose(out);
        return;
    }
    Group g;
    int i = 0;
    while (fread(&g, sizeof(Group), 1, in) == 1)
        if (++i != k)
            fwrite(&g, sizeof(Group), 1, out);
    fclose(in);
    fclose(out);
    remove(DATA_FILE);
    rename(TEMP_FILE, DATA_FILE);
    cout << "Запис " << k << " видалено" << endl;
}

/// <summary>
/// Запис одного рядка результату у файл результатів
/// </summary>
void putResult(FILE* out, const Group* g, const Student* s)
{
    Result r;
    memset(&r, 0, sizeof(Result));
    copyStr(r.surname, s->surname);
    copyStr(r.group, g->group);
    copyStr(r.faculty, g->faculty);
    r.avg = avgStud(s);
    fwrite(&r, sizeof(Result), 1, out);
}

/// <summary>
/// Зчитування файлу результатів і виведення у вигляді таблиці
/// </summary>
/// <param name="fname"> файл результатів </param>
/// <param name="type"> 1 - таблиця студентів, 3 - таблиця факультетів </param>
void printResults(const char* fname, int type)
{
    FILE* f = fopen(fname, "rb");
    if (!f)
    {
        cout << "Помилка: не вдалося відкрити файл " << fname << endl;
        return;
    }
    Result r;
    int i = 0;
    line(75);
    cell("№", 3);
    if (type == 1) { cell("Прізвище", 14); cell("Група", 8); cell("Факультет", 22); }
    else cell("Факультет", 22);
    cout << "Середній бал" << endl;
    line(75);
    while (fread(&r, sizeof(Result), 1, f) == 1)
    {
        cellNum(++i, 3);
        if (type == 1) { cell(r.surname, 14); cell(r.group, 8); cell(r.faculty, 22); }
        else cell(r.faculty, 22);
        printDbl(r.avg);
        cout << endl;
    }
    fclose(f);
    if (i == 0) cout << "Нічого не знайдено" << endl;
    else cout << "Результати записано у файл " << fname << endl;
}

/// <summary>
/// Запит 1: студенти із середнім балом "добре" (від 3.5 до 4.5)
/// </summary>
void query1()
{
    ifstream f(DATA_FILE, ios::binary | ios::in);
    FILE* out = fopen(RES1_FILE, "wb");
    if (!f || !out)
    {
        cout << "Помилка відкриття файлу!" << endl;
        if (out) fclose(out);
        return;
    }
    Group g;
    while (f.read((char*)&g, sizeof(Group)))
        for (int j = 0; j < g.studCount; j++)
        {
            double a = avgStud(g.st + j);
            if (a >= 3.5 && a < 4.5)
                putResult(out, &g, g.st + j);
        }
    f.close();
    fclose(out);
    printResults(RES1_FILE, 1);
}

/// <summary>
/// Вилучення з бінарного файлу студентів першого курсу з трьома двійками
/// (група, де не залишилось студентів, видаляється)
/// </summary>
void removeBadFirstYear()
{
    FILE* in = fopen(DATA_FILE, "rb");
    FILE* out = fopen(TEMP_FILE, "wb");
    if (!in || !out)
    {
        cout << "Помилка відкриття файлу!" << endl;
        if (in) fclose(in);
        if (out) fclose(out);
        return;
    }
    Group g;
    while (fread(&g, sizeof(Group), 1, in) == 1)
    {
        if (g.course == 1)
        {
            int k = 0;                              // нова кількість студентів
            for (int j = 0; j < g.studCount; j++)
                if (countTwos(g.st + j) < 3)
                    g.st[k++] = g.st[j];
            memset(g.st + k, 0, (g.studCount - k) * sizeof(Student));
            g.studCount = k;
        }
        if (g.studCount > 0)
            fwrite(&g, sizeof(Group), 1, out);
    }
    fclose(in);
    fclose(out);
    remove(DATA_FILE);
    rename(TEMP_FILE, DATA_FILE);
    cout << "Студентів вилучено з файлу " << DATA_FILE << endl;
}

/// <summary>
/// Запит 2: студенти першого курсу, які мають три двійки
/// </summary>
void query2()
{
    ifstream f(DATA_FILE, ios::binary | ios::in);
    FILE* out = fopen(RES2_FILE, "wb");
    if (!f || !out)
    {
        cout << "Помилка відкриття файлу!" << endl;
        if (out) fclose(out);
        return;
    }
    Group g;
    int cnt = 0;
    while (f.read((char*)&g, sizeof(Group)))
        if (g.course == 1)
            for (int j = 0; j < g.studCount; j++)
                if (countTwos(g.st + j) >= 3)
                {
                    putResult(out, &g, g.st + j);
                    cnt++;
                }
    f.close();
    fclose(out);
    printResults(RES2_FILE, 1);

    if (cnt > 0)
    {
        char ans[MAXS];
        readStr("Вилучити цих студентів з бінарного файлу? (y/n): ", ans);
        if (ans[0] == 'y' || ans[0] == 'Y')
            removeBadFirstYear();
    }
}

/// <summary>
/// Запит 3: факультети за зростанням успішності студентів
/// </summary>
void query3()
{
    char names[MAXF][MAXS];     // назви факультетів
    double sum[MAXF];           // сума середніх балів студентів
    int cnt[MAXF];              // кількість студентів
    double avg[MAXF];           // середній бал факультету
    int fc = 0;                 // кількість факультетів

    ifstream f(DATA_FILE, ios::binary | ios::in);
    if (!f)
    {
        cout << "Помилка: не вдалося відкрити файл " << DATA_FILE << endl;
        return;
    }
    Group g;
    while (f.read((char*)&g, sizeof(Group)))
    {
        int idx = -1;
        for (int i = 0; i < fc; i++)
            if (strcmp(names[i], g.faculty) == 0) { idx = i; break; }
        if (idx == -1)
        {
            if (fc == MAXF) continue;
            idx = fc++;
            copyStr(names[idx], g.faculty);
            sum[idx] = 0;
            cnt[idx] = 0;
        }
        for (int j = 0; j < g.studCount; j++)
        {
            sum[idx] += avgStud(g.st + j);
            cnt[idx]++;
        }
    }
    f.close();

    for (int i = 0; i < fc; i++)
        avg[i] = cnt[i] ? sum[i] / cnt[i] : 0;

    // сортування бульбашкою за зростанням середнього балу
    for (int i = 0; i < fc - 1; i++)
        for (int j = 0; j < fc - 1 - i; j++)
            if (avg[j] > avg[j + 1])
            {
                double t = avg[j]; avg[j] = avg[j + 1]; avg[j + 1] = t;
                char tmp[MAXS];
                copyStr(tmp, names[j]);
                copyStr(names[j], names[j + 1]);
                copyStr(names[j + 1], tmp);
            }

    FILE* out = fopen(RES3_FILE, "wb");
    if (!out) { cout << "Помилка відкриття файлу!" << endl; return; }
    for (int i = 0; i < fc; i++)
    {
        Result r;
        memset(&r, 0, sizeof(Result));
        copyStr(r.faculty, names[i]);
        r.avg = avg[i];
        fwrite(&r, sizeof(Result), 1, out);
    }
    fclose(out);
    printResults(RES3_FILE, 3);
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
            << "3 - записати масив до бінарного файлу" << endl
            << "4 - вивести вміст бінарного файлу" << endl
            << "5 - додати записи до файлу" << endl
            << "6 - замінити запис у файлі" << endl
            << "7 - видалити запис з файлу" << endl
            << "8 - запит 1: студенти із середнім балом \"добре\"" << endl
            << "9 - запит 2: студенти 1 курсу з трьома двійками" << endl
            << "10 - запит 3: факультети за зростанням успішності" << endl
            << "0 - вихід" << endl;
        choose = readInt("Ваш вибір: ");
        if (choose == 3 && n == 0)
        {
            cout << "Спочатку створіть масив!" << endl;
            continue;
        }
        if (choose >= 4 && choose <= 10 && fileCount() == 0)
        {
            cout << "Спочатку створіть бінарний файл (пункти 1-3)!" << endl;
            continue;
        }
        switch (choose)
        {
        case 1: inputKeyboard();  break;
        case 2: inputRandom();    break;
        case 3: writeArray();     break;
        case 4: printFile();      break;
        case 5: appendRecords();  break;
        case 6: replaceRecord();  break;
        case 7: deleteRecord();   break;
        case 8: query1();         break;
        case 9: query2();         break;
        case 10: query3();        break;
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