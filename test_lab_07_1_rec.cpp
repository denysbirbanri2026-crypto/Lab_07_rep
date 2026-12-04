// test_lab_07_1_rec.cpp
// Unit-тест для lab_07_1_rec.cpp (CalcRows, Sort, Change, CreateRows – рекурсивні).

#define main program_main      // щоб підключити функції без main() програми
#include "lab_07_1_rec.cpp"
#undef main

#include <iostream>
using namespace std;

static int passed = 0, failed = 0;

#define CHECK(cond, name)                                  \
    do {                                                   \
        if (cond) { passed++; cout << "[ PASS ] " << name << endl; } \
        else      { failed++; cout << "[ FAIL ] " << name << endl; } \
    } while (0)

// створює матрицю rows x cols із масиву значень
int** Make(const int rows, const int cols, const int* data)
{
    int** m = new int*[rows];
    for (int i = 0; i < rows; i++)
    {
        m[i] = new int[cols];
        for (int j = 0; j < cols; j++)
            m[i][j] = data[i * cols + j];
    }
    return m;
}

bool Equal(int** m, const int rows, const int cols, const int* data)
{
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (m[i][j] != data[i * cols + j])
                return false;
    return true;
}

void Free(int** m, const int rows)
{
    for (int i = 0; i < rows; i++)
        delete[] m[i];
    delete[] m;
}

int main()
{
    cout << "=== Unit-тест lab_07_1_rec ===" << endl;

    // --- Calc: змішана матриця
    {
        const int d[12] = { 5, -5, 10, 3,
                            0,  7, 15, -10,
                            20, -1, 25, 8 };
        const int e[12] = { 5, 0, 10, 0,
                            0, 0, 15, 0,
                            20, 0, 25, 0 };
        int** m = Make(3, 4, d);
        int S = -1, k = -1;
        S = 0; k = 0;
        CalcRows(m, 3, 4, 0, S, k);
        CHECK(k == 7, "CalcRows: кількість елементів k = 7");
        CHECK(S == 2, "CalcRows: сума елементів S = 2");
        CHECK(Equal(m, 3, 4, e), "CalcRows: потрібні елементи замінено нулями, решта не змінена");
        Free(m, 3);
    }
    // --- Calc: усі елементи - додатні кратні 5 (жоден не підходить)
    {
        const int d[4] = { 5, 10, 15, 50 };
        int** m = Make(2, 2, d);
        int S = -1, k = -1;
        S = 0; k = 0;
        CalcRows(m, 2, 2, 0, S, k);
        CHECK(k == 0 && S == 0, "CalcRows: жоден елемент не підходить (k = 0, S = 0)");
        CHECK(Equal(m, 2, 2, d), "CalcRows: матриця не змінилась");
        Free(m, 2);
    }
    // --- Calc: нуль і від'ємні кратні 5 підходять
    {
        const int d[3] = { 0, -5, -10 };
        int** m = Make(1, 3, d);
        int S = 0, k = 0;
        S = 0; k = 0;
        CalcRows(m, 1, 3, 0, S, k);
        CHECK(k == 3 && S == -15, "CalcRows: 0 та від'ємні кратні 5 враховуються (k = 3, S = -15)");
        Free(m, 1);
    }
    // --- Change
    {
        const int d[6] = { 1, 2, 3,
                           4, 5, 6 };
        const int e[6] = { 4, 5, 6,
                           1, 2, 3 };
        int** m = Make(2, 3, d);
        Change(m, 0, 1, 3, 0);
        CHECK(Equal(m, 2, 3, e), "Change: рядки поміняно місцями");
        Free(m, 2);
    }
    // --- Sort: з однаковими елементами в 1-му та 2-му стовпчиках
    {
        const int d[16] = { 3, 1, 9, 0,
                            1, 5, 2, 0,
                            3, 4, 1, 0,
                            1, 5, 7, 0 };
        const int e[16] = { 1, 5, 2, 0,
                            1, 5, 7, 0,
                            3, 4, 1, 0,
                            3, 1, 9, 0 };
        int** m = Make(4, 4, d);
        Sort(m, 4, 4, 0);
        CHECK(Equal(m, 4, 4, e), "Sort: ключі (стовпчик 1 зрост., 2 спад., 3 зрост.)");
        Free(m, 4);
    }
    // --- Sort: уже впорядкована матриця
    {
        const int d[9] = { 1, 5, 2,
                           2, 4, 1,
                           3, 0, 0 };
        int** m = Make(3, 3, d);
        Sort(m, 3, 3, 0);
        CHECK(Equal(m, 3, 3, d), "Sort: впорядкована матриця не змінюється");
        Free(m, 3);
    }
    // --- Create: значення в межах діапазону
    {
        const int rows = 7, cols = 6, Low = -42, High = 51;
        bool ok = true;
        int** m = new int*[rows];
        for (int i = 0; i < rows; i++) m[i] = new int[cols];
        for (int t = 0; t < 500 && ok; t++)
        {
            CreateRows(m, rows, cols, Low, High, 0);
            for (int i = 0; i < rows; i++)
                for (int j = 0; j < cols; j++)
                    if (m[i][j] < Low || m[i][j] > High) ok = false;
        }
        CHECK(ok, "CreateRows: усі елементи належать діапазону [-42; 51]");
        Free(m, rows);
    }

    cout << "-------------------------------" << endl;
    cout << "Passed: " << passed << ", Failed: " << failed << endl;
    return failed == 0 ? 0 : 1;
}
