// Стандарт С++11:

#include <iostream>
#include <climits>

bool is_int(double);

int main()
{
    using namespace std;
    double num;
    cout << "Эй, чувак! Введи целое число: ";
    cin >> num;
    while (!is_int(num))
    {
        cout << "Выход за пределы диапазона. Повтори снова: ";
        cin >> num;
    }
    int vol = int(num);
    cout << "Ты ввел целое число " << vol << "\nПока\n";
    return 0;
}

bool is_int(double x)
{
    if (x <= INT_MAX && x >= INT_MIN)
        return true;
    else
        return false;
}