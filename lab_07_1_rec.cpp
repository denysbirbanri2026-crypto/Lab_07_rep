// lab_07_1_rec.cpp
// Лабораторна робота № 7.1 (рекурсивний спосіб).
// Пошук заданих елементів та впорядкування рядків / стовпчиків матриці.
// Варіант 3

#include <iostream>
#include <iomanip>
#include <time.h>

using namespace std;

// Формує рядок rowNo матриці випадковими числами (рекурсія по стовпчиках colNo)
void CreateRow(int** T, const int rowNo, const int colCount, const int Low,
                                             const int High, int colNo);
// Формує всю матрицю (рекурсія по рядках rowNo)
void CreateRows(int** T, const int rowCount, const int colCount, const int Low,
                                             const int High, int rowNo);
// Виводить рядок rowNo матриці (рекурсія по стовпчиках colNo)
void PrintRow(int** T, const int rowNo, const int colCount, int colNo);
// Виводить усі рядки матриці (рекурсія по рядках rowNo)
void PrintRows(int** T, const int rowCount, const int colCount, int rowNo);
// Перевіряє критерій: усі елементи, крім додатних кратних 5
bool IsSelected(const int x);
// Опрацьовує рядок rowNo: рахує k і S, замінює елементи нулями (рекурсія по colNo)
void CalcRow(int** T, const int rowNo, const int colCount, int colNo,
                                             int& S, int& k);
// Опрацьовує всі рядки матриці (рекурсія по рядках rowNo)
void CalcRows(int** T, const int rowCount, const int colCount, int rowNo,
                                             int& S, int& k);
// Перевіряє, чи треба поміняти місцями рядки rowNo та rowNo + 1
// (ключі: стовпчик 0 - зростання, 1 - спадання, 2 - зростання)
bool NeedChange(int** T, const int rowNo);
// Міняє місцями рядки row1 та row2 (рекурсія по стовпчиках colNo)
void Change(int** T, const int row1, const int row2, const int colCount, int colNo);
// Один прохід методу обміну («бульбашки») (рекурсія по рядках rowNo)
void SortPass(int** T, const int rowCount, const int colCount, const int pass,
                                             int rowNo);
// Впорядковує рядки матриці (рекурсія по номеру проходу pass)
void Sort(int** T, const int rowCount, const int colCount, int pass);

int main()
{
    srand((unsigned)time(NULL));

    int Low = -42;      // нижня межа діапазону значень елементів
    int High = 51;      // верхня межа діапазону значень елементів

    int rowCount = 7;   // кількість рядків матриці
    int colCount = 6;   // кількість стовпчиків матриці

    int** T = new int*[rowCount];
    for (int i = 0; i < rowCount; i++)
        T[i] = new int[colCount];

    CreateRows(T, rowCount, colCount, Low, High, 0);
    cout << "Початкова матриця:" << endl;
    PrintRows(T, rowCount, colCount, 0);

    Sort(T, rowCount, colCount, 0);
    cout << endl << "Матриця після впорядкування:" << endl;
    PrintRows(T, rowCount, colCount, 0);

    int S = 0;          // сума елементів, що задовольняють критерій
    int k = 0;          // кількість елементів, що задовольняють критерій
    CalcRows(T, rowCount, colCount, 0, S, k);
    cout << endl << "S = " << S << endl;
    cout << "k = " << k << endl;
    cout << endl << "Матриця після заміни елементів нулями:" << endl;
    PrintRows(T, rowCount, colCount, 0);

    for (int i = 0; i < rowCount; i++)
        delete[] T[i];
    delete[] T;

    return 0;
}

void CreateRow(int** T, const int rowNo, const int colCount, const int Low,
                                             const int High, int colNo)
{
    if (colNo >= colCount)
        return;
    T[rowNo][colNo] = Low + rand() % (High - Low + 1);
    CreateRow(T, rowNo, colCount, Low, High, colNo + 1);
}

void CreateRows(int** T, const int rowCount, const int colCount, const int Low,
                                             const int High, int rowNo)
{
    if (rowNo >= rowCount)
        return;
    CreateRow(T, rowNo, colCount, Low, High, 0);
    CreateRows(T, rowCount, colCount, Low, High, rowNo + 1);
}

void PrintRow(int** T, const int rowNo, const int colCount, int colNo)
{
    if (colNo >= colCount)
    {
        cout << endl;
        return;
    }
    cout << setw(4) << T[rowNo][colNo];
    PrintRow(T, rowNo, colCount, colNo + 1);
}

void PrintRows(int** T, const int rowCount, const int colCount, int rowNo)
{
    if (rowNo >= rowCount)
        return;
    PrintRow(T, rowNo, colCount, 0);
    PrintRows(T, rowCount, colCount, rowNo + 1);
}

bool IsSelected(const int x)
{
    return !(x > 0 && x % 5 == 0);
}

void CalcRow(int** T, const int rowNo, const int colCount, int colNo,
                                             int& S, int& k)
{
    if (colNo >= colCount)
        return;
    if (IsSelected(T[rowNo][colNo]))
    {
        S += T[rowNo][colNo];
        k++;
        T[rowNo][colNo] = 0;
    }
    CalcRow(T, rowNo, colCount, colNo + 1, S, k);
}

void CalcRows(int** T, const int rowCount, const int colCount, int rowNo,
                                             int& S, int& k)
{
    if (rowNo >= rowCount)
        return;
    CalcRow(T, rowNo, colCount, 0, S, k);
    CalcRows(T, rowCount, colCount, rowNo + 1, S, k);
}

bool NeedChange(int** T, const int rowNo)
{
    return (T[rowNo][0] > T[rowNo + 1][0])
        ||
        (T[rowNo][0] == T[rowNo + 1][0] &&
         T[rowNo][1] < T[rowNo + 1][1])
        ||
        (T[rowNo][0] == T[rowNo + 1][0] &&
         T[rowNo][1] == T[rowNo + 1][1] &&
         T[rowNo][2] > T[rowNo + 1][2]);
}

void Change(int** T, const int row1, const int row2, const int colCount, int colNo)
{
    if (colNo >= colCount)
        return;
    int tmp = T[row1][colNo];
    T[row1][colNo] = T[row2][colNo];
    T[row2][colNo] = tmp;
    Change(T, row1, row2, colCount, colNo + 1);
}

void SortPass(int** T, const int rowCount, const int colCount, const int pass,
                                             int rowNo)
{
    if (rowNo >= rowCount - pass - 1)
        return;
    if (NeedChange(T, rowNo))
        Change(T, rowNo, rowNo + 1, colCount, 0);
    SortPass(T, rowCount, colCount, pass, rowNo + 1);
}

void Sort(int** T, const int rowCount, const int colCount, int pass)
{
    if (pass >= rowCount - 1)
        return;
    SortPass(T, rowCount, colCount, pass, 0);
    Sort(T, rowCount, colCount, pass + 1);
}
