// lab_07_2_iter.cpp
// Лабораторна робота № 7.2.1)
// Опрацювання багатовимірних масивів ітераційними способами.
// Варіант 3

#include <iostream>
#include <iomanip>
#include <time.h>

using namespace std;

// Формує матрицю a (k x n) випадковими цілими з діапазону [Low; High]
void Create(int** a, const int k, const int n, const int Low, const int High);
// Виводить матрицю на екран у вигляді таблиці
void Print(int** a, const int k, const int n);
// Повертає мінімальний елемент рядка з номером rowNo
int MinInRow(int** a, const int rowNo, const int n);
// Повертає суму мінімальних елементів по всіх рядках матриці
int SumRowMins(int** a, const int k, const int n);

int main()
{
    srand((unsigned)time(NULL));

    int Low = -50;      // нижня межа діапазону значень елементів
    int High = 50;      // верхня межа діапазону значень елементів

    int k;              // кількість рядків матриці
    int n;              // кількість стовпчиків матриці
    cout << "k = "; cin >> k;
    cout << "n = "; cin >> n;
    if (k <= 0 || n <= 0)
    {
        cout << "k та n мають бути додатними" << endl;
        return 1;
    }

    int** a = new int*[k];
    for (int i = 0; i < k; i++)
        a[i] = new int[n];

    Create(a, k, n, Low, High);
    Print(a, k, n);

    cout << "sum of row minimums = " << SumRowMins(a, k, n) << endl;

    for (int i = 0; i < k; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

void Create(int** a, const int k, const int n, const int Low, const int High)
{
    for (int i = 0; i < k; i++)
        for (int j = 0; j < n; j++)
            a[i][j] = Low + rand() % (High - Low + 1);
}

void Print(int** a, const int k, const int n)
{
    cout << endl;
    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < n; j++)
            cout << setw(4) << a[i][j];
        cout << endl;
    }
    cout << endl;
}

int MinInRow(int** a, const int rowNo, const int n)
{
    int min = a[rowNo][0];
    for (int j = 1; j < n; j++)
        if (a[rowNo][j] < min)
            min = a[rowNo][j];
    return min;
}

int SumRowMins(int** a, const int k, const int n)
{
    int sum = 0;
    for (int i = 0; i < k; i++)
        sum += MinInRow(a, i, n);
    return sum;
}
