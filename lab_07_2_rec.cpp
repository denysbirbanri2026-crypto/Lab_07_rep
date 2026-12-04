// lab_07_2_rec.cpp
// Лабораторна робота № 7.2.2)
// Опрацювання багатовимірних масивів рекурсивними способами.
// Варіант 3

#include <iostream>
#include <iomanip>
#include <time.h>

using namespace std;

// Формує рядок rowNo матриці (рекурсія по стовпчиках colNo)
void CreateRow(int** a, const int rowNo, const int n, const int Low,
                                              const int High, int colNo);
// Формує всі рядки матриці (рекурсія по рядках rowNo)
void CreateRows(int** a, const int k, const int n, const int Low,
                                              const int High, int rowNo);
// Виводить рядок rowNo матриці (рекурсія по стовпчиках colNo)
void PrintRow(int** a, const int rowNo, const int n, int colNo);
// Виводить усі рядки матриці (рекурсія по рядках rowNo)
void PrintRows(int** a, const int k, const int n, int rowNo);
// Повертає мінімальний елемент рядка rowNo, починаючи зі стовпчика colNo
int MinInRow(int** a, const int rowNo, const int n, int colNo);
// Повертає суму мінімальних елементів рядків, починаючи з рядка rowNo
int SumRowMins(int** a, const int k, const int n, int rowNo);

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
    cout << endl;

    int** a = new int*[k];
    for (int i = 0; i < k; i++)
        a[i] = new int[n];

    CreateRows(a, k, n, Low, High, 0);
    PrintRows(a, k, n, 0);

    cout << "sum of row minimums = " << SumRowMins(a, k, n, 0) << endl;

    for (int i = 0; i < k; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

void CreateRow(int** a, const int rowNo, const int n, const int Low,
                                              const int High, int colNo)
{
    a[rowNo][colNo] = Low + rand() % (High - Low + 1);
    if (colNo < n - 1)
        CreateRow(a, rowNo, n, Low, High, colNo + 1);
}

void CreateRows(int** a, const int k, const int n, const int Low,
                                              const int High, int rowNo)
{
    CreateRow(a, rowNo, n, Low, High, 0);
    if (rowNo < k - 1)
        CreateRows(a, k, n, Low, High, rowNo + 1);
}

void PrintRow(int** a, const int rowNo, const int n, int colNo)
{
    cout << setw(4) << a[rowNo][colNo];
    if (colNo < n - 1)
        PrintRow(a, rowNo, n, colNo + 1);
    else
        cout << endl;
}

void PrintRows(int** a, const int k, const int n, int rowNo)
{
    PrintRow(a, rowNo, n, 0);
    if (rowNo < k - 1)
        PrintRows(a, k, n, rowNo + 1);
    else
        cout << endl;
}

int MinInRow(int** a, const int rowNo, const int n, int colNo)
{
    if (colNo == n - 1)
        return a[rowNo][colNo];
    int minRest = MinInRow(a, rowNo, n, colNo + 1);
    return (a[rowNo][colNo] < minRest) ? a[rowNo][colNo] : minRest;
}

int SumRowMins(int** a, const int k, const int n, int rowNo)
{
    if (rowNo == k - 1)
        return MinInRow(a, rowNo, n, 0);
    return MinInRow(a, rowNo, n, 0) + SumRowMins(a, k, n, rowNo + 1);
}
