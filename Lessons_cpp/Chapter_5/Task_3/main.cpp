// Стандарт С++20

#include <iostream>
#include <format>

int main()
{
    long double volume{0.0L};
    long double vol_result{0.0L};
    do                                      // Сначала действие;
    {
        std::cout << "Введите значение (для завершения программы 0): ";
        std::cin >> volume;

        vol_result += volume;
        std::cout << std::format("Сумма введенных значений = {:.4f}\n", vol_result);
    } while (volume != 0);                  // Затем проверка. Если истина, цикл возвращается к действию. В противном случае ложь (выход из цикла);
    std::cout << "Программа завершена\n";
}



// Стандарт С++23/С++26
/*
#include <iostream>
#include <print>

int main()
{
    long double volume{0.0L};
    long double vol_result{0.0L};
    do                                      // Сначала действие;
    {
        std::print("Введите значение (для завершения программы 0): ");
        std::cin >> volume;

        vol_result += volume;
        std::println("Сумма введенных значений = {:.4f}", vol_result);
    } while (volume != 0);                  // Затем проверка. Если истина, цикл возвращается к действию. В противном случае ложь (выход из цикла);
    std::println("Программа завершена");
}
*/