// Стандарт С++20

#include <iostream>
#include <string_view>
#include <format>
#include <array>
#include <cstddef>

int main()
{
    constexpr std::size_t month_year{12};                // Инициализация константной переменной, вычисленная на этапе компиляции;

    std::size_t total_books{0};

    constexpr  std::array<std::string_view, month_year> months
    {
        "Январь",
        "Февраль",
        "Март",
        "Апрель",
        "Май",
        "Июнь",
        "Июль",
        "Август",
        "Сентябрь",
        "Октябрь",
        "Ноябрь",
        "Декабрь"
    };

    std::array<std::size_t, month_year> monthly_sales{};

    std::cout << "Заполните количество проданных книг за месяц:\n";

    for (std::size_t count{0}; count < month_year; ++count) // Определение внешнего цикла for. 1 - инициализация переменной-счетчика беззнакового типа. 2 - выражение сравнения. Если переменные станут равны друг другу, цикл завершится. 3 - выражение итерации, с каждым циклом значение переменной увеличивается на 1;
    {
        std::cout << std::format("{:<10}", std::format("{}:", months[count]));
        std::cin >> monthly_sales[count];
    }

    for (const std::size_t sales : monthly_sales)   // Определение цикла for. Константной переменной типа size_t через ":" с каждой итерацией присваиваются по очереди элементы массива. После перебора всех элементов массива, цикл завершается, программа идет дальше;
        total_books += sales;

    std::cout << std::format("Всего проданных книг за год {} штук.\n", total_books);
}



// Стандарт С++23/С++26
/*
#include <iostream>
#include <string_view>
#include <print>
#include <format>
#include <array>
#include <cstddef>

int main()
{
    constexpr std::size_t month_year{12};                // Инициализация константной переменной, вычисленная на этапе компиляции;

    std::size_t total_books{0};

    constexpr std::array<std::string_view, month_year> months
    {
        "Январь",
        "Февраль",
        "Март",
        "Апрель",
        "Май",
        "Июнь",
        "Июль",
        "Август",
        "Сентябрь",
        "Октябрь",
        "Ноябрь",
        "Декабрь"
    };

    std::array<std::size_t, month_year> monthly_sales{};

    std::println("Заполните количество проданных книг за месяц:");

    for (std::size_t count{0}; count < month_year; ++count) // Определение внешнего цикла for. 1 - инициализация переменной-счетчика беззнакового типа. 2 - выражение сравнения. Если переменные станут равны друг другу, цикл завершится. 3 - выражение итерации, с каждым циклом значение переменной увеличивается на 1;
    {
        std::print("{:<10}", std::format("{}:", months[count]));
        std::cin >> monthly_sales[count];
    }

    for (const std::size_t sales : monthly_sales)   // Определение цикла for. Константной переменной типа size_t через ":" с каждой итерацией присваиваются по очереди элементы массива. После перебора всех элементов массива, цикл завершается, программа идет дальше;
        total_books += sales;

    std::println("Всего проданных книг за год {} штук.", total_books);
}
*/