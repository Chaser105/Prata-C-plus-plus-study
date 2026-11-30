// Стандарт С++20

#include <iostream>
#include <format>
#include <cstdint>

int main()
{
    std::int64_t vol_from{0};
    std::int64_t vol_to{0};
    std::int64_t sum_range{0};

    std::cout << "Введите начальное и конечное значения для расчета: ";
    std::cin >> vol_from >> vol_to;

    for (std::int64_t count = vol_from; count <= vol_to; ++count)       // Определение цикла for. 1 - инициализация переменной-счетчика знакового типа, которому присваивается начало диапазона. 2 - выражение сравнения. Если переменная-счетчик станет больше значения конечного диапазона, цикл завершится. 3 - выражение итерации, с каждым циклом значение переменной увеличивается на 1;
        sum_range += count;

    std::cout << std::format("Сумма диапазона от {} до {} = {}\n", vol_from, vol_to, sum_range);
}


// Стандарт С++23/С++26
/*
#include <iostream>
#include <print>
#include <cstdint>

int main()
{
    std::int64_t vol_from{0};
    std::int64_t vol_to{0};
    std::int64_t sum_range{0};

    std::print("Введите начальное и конечное значения для расчета: ");
    std::cin >> vol_from >> vol_to;

    for (std::int64_t count = vol_from; count <= vol_to; ++count) // Определение цикла for. 1 - инициализация переменной-счетчика знакового типа, которому присваивается начало диапазона. 2 - выражение сравнения. Если переменная-счетчик станет больше значения конечного диапазона, цикл завершится. 3 - выражение итерации, с каждым циклом значение переменной увеличивается на 1;
        sum_range += count;

    std::println("Сумма диапазона от {} до {} = {}", vol_from, vol_to, sum_range);
}
*/