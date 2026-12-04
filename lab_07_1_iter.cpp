// lab_07_1_iter.cpp
// Лабораторна робота № 7.1.
// Пошук заданих елементів та впорядкування рядків / стовпчиків матриці.
// Варіант 3

#include <iostream>
#include <iomanip>
#include <time.h>

using namespace std;

// Формує матрицю T випадковими цілими числами з діапазону [Low; High]
void Create(int** T, const int rowCount, const int colCount, const int Low,
                                                             const int High);
// Виводить матрицю T на екран у вигляді таблиці
void Print(int** T, const int rowCount, const int colCount);
// Впорядковує рядки матриці за ключами: колонка 0 - зростання,
// колонка 1 - спадання, колонка 2 - зростання
void Sort(int** T, const int rowCount, const int colCount);
// Міняє місцями рядки row1 та row2 матриці
void Change(int** T, const int row1, const int row2, const int colCount);
// Перевіряє критерій: усі елементи, крім додатних кратних 5
bool IsSelected(const int x);
// Обчислює кількість k та суму S елементів, що задовольняють критерій,
// і замінює ці елементи нулями
void Calc(int** T, const int rowCount, const int colCount, int& S, int& k);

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

    Create(T, rowCount, colCount, Low, High);
    cout << "Початкова матриця:";
    Print(T, rowCount, colCount);

    Sort(T, rowCount, colCount);
    cout << "Матриця після впорядкування:";
    Print(T, rowCount, colCount);

    int S = 0;          // сума елементів, що задовольняють критерій
    int k = 0;          // кількість елементів, що задовольняють критерій
    Calc(T, rowCount, colCount, S, k);
    cout << "S = " << S << endl;
    cout << "k = " << k << endl;
    cout << "Матриця після заміни елементів нулями:";
    Print(T, rowCount, colCount);

    for (int i = 0; i < rowCount; i++)
        delete[] T[i];
    delete[] T;

    return 0;
}

void Create(int** T, const int rowCount, const int colCount, const int Low,
                                                             const int High)
{
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            T[i][j] = Low + rand() % (High - Low + 1);
}

void Print(int** T, const int rowCount, const int colCount)
{
    cout << endl;
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
            cout << setw(4) << T[i][j];
        cout << endl;
    }
    cout << endl;
}

void Sort(int** T, const int rowCount, const int colCount)
{
    // метод обміну («бульбашки») для рядків матриці
    for (int i0 = 0; i0 < rowCount - 1; i0++)
        for (int i1 = 0; i1 < rowCount - i0 - 1; i1++)
            if ((T[i1][0] > T[i1 + 1][0])
                ||
                (T[i1][0] == T[i1 + 1][0] &&
                 T[i1][1] < T[i1 + 1][1])
                ||
                (T[i1][0] == T[i1 + 1][0] &&
                 T[i1][1] == T[i1 + 1][1] &&
                 T[i1][2] > T[i1 + 1][2]))
                Change(T, i1, i1 + 1, colCount);
}

void Change(int** T, const int row1, const int row2, const int colCount)
{
    int tmp;
    for (int j = 0; j < colCount; j++)
    {
        tmp = T[row1][j];
        T[row1][j] = T[row2][j];
        T[row2][j] = tmp;
    }
}

bool IsSelected(const int x)
{
    return !(x > 0 && x % 5 == 0);
}

void Calc(int** T, const int rowCount, const int colCount, int& S, int& k)
{
    S = 0;
    k = 0;
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            if (IsSelected(T[i][j]))
            {
                S += T[i][j];
                k++;
                T[i][j] = 0;
            }
}
