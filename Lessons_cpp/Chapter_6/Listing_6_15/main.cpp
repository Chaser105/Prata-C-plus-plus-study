// Стандарт С++11:

#include <iostream>
#include <fstream>

int main()
{
    using namespace std;
    char automobile[50];
    int year;
    double a_price;
    double d_price;
    ofstream outFile;
    outFile.open("carinfo.txt");
    cout << "Введите производителя модели автомобиля: ";
    cin.getline(automobile, 50);
    cout << "Введите год выпуска: ";
    cin >> year;
    cout << "Введите начальную цену: ";
    cin >> a_price;
    d_price = 0.913 * a_price;

    cout << fixed;
    cout.precision(2);
    cout.setf(ios_base::showpoint);
    cout << "Производитель и модель: " << automobile << endl;
    cout << "Год выпуска: " << year << endl;
    cout << "Начальная цена $" << a_price << endl;
    cout << "Конечная цена $" << d_price << endl;

    outFile << fixed;
    outFile.precision(2);
    outFile.setf(ios_base::showpoint);
    outFile << "Производитель и модель: " << automobile << endl;
    outFile << "Год выпуска: " << endl;
    outFile << "Начальная цена $" << a_price << endl;
    outFile << "Конечная цена $" << d_price << endl;
    outFile.close();
    return 0;
}