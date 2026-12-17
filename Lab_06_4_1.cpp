// Lab_06_4_1.cpp
// Лабораторна робота № 6.4. Опрацювання та впорядкування одновимірних динамічних масивів.
// Ітераційний спосіб. Варіант 8.
// Кучер Софія
//
// 1. У одновимірному динамічному масиві, що складається з n дійсних елементів, обчислити:
//    1.1. Номер мінімального елементу масиву.
//    1.2. Суму елементів масиву, розташованих між першим і другим від'ємними елементами.
// 2. Перетворити масив – переставити місцями його елементи так, щоб спочатку
//    розташовувалися всі елементи, модуль яких не перевищує одиниці, а потім – всі інші.
//    Слід зберегти відносне розташування елементів масиву.
// Параметр n вводиться з клавіатури.

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace std;

// формування масиву випадковими дійсними числами з діапазону [Low, High]
void Create(double* a, const int size, const double Low, const double High)
{
    for (int i = 0; i < size; i++)
        a[i] = Low + (High - Low) * rand() / RAND_MAX;
}

// виведення масиву в рядок
void Print(const double* a, const int size)
{
    for (int i = 0; i < size; i++)
        cout << setw(7) << a[i];
    cout << endl;
}

// повертає номер (індекс, від 0) мінімального елемента масиву
int IndexOfMin(const double* a, const int size)
{
    int imin = 0;
    for (int i = 1; i < size; i++)
        if (a[i] < a[imin])
            imin = i;
    return imin;
}

// повертає індекс першого від'ємного елемента, починаючи з позиції start, або -1
int FindNegative(const double* a, const int size, const int start)
{
    for (int i = start; i < size; i++)
        if (a[i] < 0)
            return i;
    return -1;
}

// повертає суму елементів з індексами від first до last включно
double SumRange(const double* a, const int first, const int last)
{
    double s = 0;
    for (int i = first; i <= last; i++)
        s += a[i];
    return s;
}

// чи не перевищує модуль числа одиницю
bool IsSmall(const double x)
{
    return fabs(x) <= 1;
}

// перетворення масиву: спочатку елементи з |a[i]| <= 1, потім – всі інші;
// відносне розташування зберігається (елементи переписуються через допоміжний масив)
void Rearrange(double* a, const int size)
{
    double* t = new double[size];
    int k = 0;
    for (int i = 0; i < size; i++)      // спочатку – елементи з модулем <= 1
        if (IsSmall(a[i]))
            t[k++] = a[i];
    for (int i = 0; i < size; i++)      // потім – всі інші
        if (!IsSmall(a[i]))
            t[k++] = a[i];
    for (int i = 0; i < size; i++)      // результат – назад у масив a
        a[i] = t[i];
    delete[] t;
}

int main()
{
    srand((unsigned)time(NULL));    // ініціалізація генератора випадкових чисел

    int n;
    do {
        cout << "n = "; cin >> n;
    } while (n < 1);

    double* a = new double[n];      // динамічний масив

    double Low  = -3;
    double High = 3;

    Create(a, n, Low, High);
    cout << fixed << setprecision(2);
    cout << "a[]       = ";
    Print(a, n);

    int imin = IndexOfMin(a, n);
    cout << "1.1. Number of min element: " << imin + 1
         << "  (index " << imin << ", value " << a[imin] << ")" << endl;

    int i1 = FindNegative(a, n, 0);             // перший від'ємний
    int i2 = (i1 == -1) ? -1 : FindNegative(a, n, i1 + 1);   // другий від'ємний
    if (i2 != -1)
        cout << "1.2. Sum between 1st and 2nd negative elements: "
             << SumRange(a, i1 + 1, i2 - 1) << endl;
    else
        cout << "1.2. There are less than two negative elements" << endl;

    Rearrange(a, n);
    cout << "2.  a[]   = ";
    Print(a, n);

    delete[] a;
    system("pause");    // щоб вікно не закривалося одразу
    return 0;
}
