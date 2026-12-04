// test_lab_07_2_rec.cpp
// Unit-тест для lab_07_2_rec.cpp (MinInRow, SumRowMins – рекурсивні).

#define main program_main
#include "lab_07_2_rec.cpp"
#undef main

#include <iostream>
using namespace std;

static int passed = 0, failed = 0;

#define CHECK(cond, name)                                  \
    do {                                                   \
        if (cond) { passed++; cout << "[ PASS ] " << name << endl; } \
        else      { failed++; cout << "[ FAIL ] " << name << endl; } \
    } while (0)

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

void Free(int** m, const int rows)
{
    for (int i = 0; i < rows; i++)
        delete[] m[i];
    delete[] m;
}

int main()
{
    cout << "=== Unit-тест lab_07_2_rec (рекурсивний) ===" << endl;

    {
        const int d[12] = {  5,  2,  9,  7,
                            -3,  8,  0,  4,
                            10, 11,  6, 12 };
        int** m = Make(3, 4, d);
        CHECK(MinInRow(m, 0, 4, 0) == 2,  "MinInRow: рядок 0, мінімум 2");
        CHECK(MinInRow(m, 1, 4, 0) == -3, "MinInRow: рядок 1, мінімум -3");
        CHECK(MinInRow(m, 2, 4, 0) == 6,  "MinInRow: рядок 2, мінімум 6");
        CHECK(SumRowMins(m, 3, 4, 0) == 5, "SumRowMins: матриця 3x4, сума 2 + (-3) + 6 = 5");
        Free(m, 3);
    }
    {
        const int d[3] = { -7, -2, -9 };
        int** m = Make(1, 3, d);
        CHECK(SumRowMins(m, 1, 3, 0) == -9, "SumRowMins: один рядок, лише від'ємні (-9)");
        Free(m, 1);
    }
    {
        const int d[4] = { 4, -1, 7, 0 };
        int** m = Make(4, 1, d);
        CHECK(SumRowMins(m, 4, 1, 0) == 10, "SumRowMins: один стовпчик, сума всіх елементів (10)");
        Free(m, 4);
    }
    {
        const int d[4] = { 3, 3, 3, 3 };
        int** m = Make(2, 2, d);
        CHECK(SumRowMins(m, 2, 2, 0) == 6, "SumRowMins: однакові елементи (6)");
        Free(m, 2);
    }

    cout << "-------------------------------" << endl;
    cout << "Passed: " << passed << ", Failed: " << failed << endl;
    return failed == 0 ? 0 : 1;
}
