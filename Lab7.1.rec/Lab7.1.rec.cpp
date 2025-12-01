// Lab_7_1_Rec.cpp
// <Назаревич Катерини>
// Лабораторна робота №7.1
// Пошук елементів та впорядкування рядків матриці (рекурсивний спосіб)
// Варіант 19

#include <iostream>
#include <iomanip>
#include <time.h>
using namespace std;

void Create(int** a, int rowCount, int colCount, int Low, int High, int i = 0, int j = 0);
void Print(int** a, int rowCount, int colCount, int i = 0, int j = 0);
void Sort(int** a, int rowCount, int colCount, int i0 = 0, int i1 = 0);
void Change(int** a, int row1, int row2, int colCount, int j = 0);
void Calc(int** a, int rowCount, int colCount, int& S, int& k, int i = 0, int j = 0);

int main()
{
    srand((unsigned)time(NULL));

    const int rowCount = 9;
    const int colCount = 5;
    const int Low = -31;
    const int High = 54;

    int** a = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    Create(a, rowCount, colCount, Low, High);
    Print(a, rowCount, colCount);

    Sort(a, rowCount, colCount);
    Print(a, rowCount, colCount);

    int S = 0;
    int k = 0;
    Calc(a, rowCount, colCount, S, k);

    cout << "S = " << S << endl;
    cout << "k = " << k << endl;

    Print(a, rowCount, colCount);

    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

//-------------------------------------------------------------
// Рекурсивне створення матриці
void Create(int** a, int rowCount, int colCount, int Low, int High, int i, int j)
{
    if (i == rowCount) return;

    a[i][j] = Low + rand() % (High - Low + 1);

    if (j < colCount - 1)
        Create(a, rowCount, colCount, Low, High, i, j + 1);
    else
        Create(a, rowCount, colCount, Low, High, i + 1, 0);
}

//-------------------------------------------------------------
// Рекурсивне виведення
void Print(int** a, int rowCount, int colCount, int i, int j)
{
    if (i == rowCount)
    {
        cout << endl;
        return;
    }

    cout << setw(5) << a[i][j];

    if (j < colCount - 1)
        Print(a, rowCount, colCount, i, j + 1);
    else
    {
        cout << endl;
        Print(a, rowCount, colCount, i + 1, 0);
    }
}

//-------------------------------------------------------------
// Рекурсивне сортування (рекурсивний bubble sort)
void Sort(int** a, int rowCount, int colCount, int i0, int i1)
{
    if (i0 == rowCount - 1) return;

    if (i1 == rowCount - i0 - 1)
    {
        Sort(a, rowCount, colCount, i0 + 1, 0);
        return;
    }

    bool needSwap =
        (a[i1][0] > a[i1 + 1][0]) ||                             // ? 1-й стовпець
        (a[i1][0] == a[i1 + 1][0] && a[i1][1] < a[i1 + 1][1]) || // ? 2-й стовпець
        (a[i1][0] == a[i1 + 1][0] && a[i1][1] == a[i1 + 1][1] &&
            a[i1][3] > a[i1 + 1][3]);                               // ? 4-й стовпець

    if (needSwap)
        Change(a, i1, i1 + 1, colCount);

    Sort(a, rowCount, colCount, i0, i1 + 1);
}

//-------------------------------------------------------------
// Рекурсивний обмін рядків
void Change(int** a, int row1, int row2, int colCount, int j)
{
    if (j == colCount) return;

    int tmp = a[row1][j];
    a[row1][j] = a[row2][j];
    a[row2][j] = tmp;

    Change(a, row1, row2, colCount, j + 1);
}

//-------------------------------------------------------------
// Рекурсивне обчислення критерія
void Calc(int** a, int rowCount, int colCount, int& S, int& k, int i, int j)
{
    if (i == rowCount) return;

    if (a[i][j] > 0 && a[i][j] % 5 != 0)
    {
        S += a[i][j];
        k++;
        a[i][j] = 0;
    }

    if (j < colCount - 1)
        Calc(a, rowCount, colCount, S, k, i, j + 1);
    else
        Calc(a, rowCount, colCount, S, k, i + 1, 0);
}
