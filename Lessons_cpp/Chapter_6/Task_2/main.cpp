// Стандарт С++20

#include <array>
#include <cstddef>
#include <iostream>
#include <format>

int main()
{
    constexpr std::size_t ar_size{10};
    std::array<double, ar_size> donate{};

    std::cout << "Введите до 10 значений пожертвований (нечисловой символ для выхода):\n";

    std::size_t count{0};
    double sum{0.0};

    // Весь ввод и проверка на нечисловой символ — в одной строчке:
    while (count < ar_size && std::cin >> donate[count])
    {
        sum += donate[count];
        ++count;
    }

    if (count == 0)
    {
        std::cout << "Нет данных для расчёта.\n";
        return 0;
    }

    const double average{sum / static_cast<double>(count)};
    std::size_t above_average{0};

    for (std::size_t i{0}; i < count; ++i)
    {
        if (donate[i] > average)
            ++above_average;
    }

    std::cout << std::format("Среднее значение: {}\n", average);
    std::cout << std::format("Количество значений больше среднего: {}\n", above_average);
}



// Стандарт С++23/С++26
/*
#include <iostream>
#include <print>
#include <array>
#include <cstddef>
#include <string>
#include <charconv>                       // Подключение заголовочного файла, где определены функции std::from_chars и std::errc;

int main()
{
    constexpr std::size_t ar_size{10};

    double sum{0.0};
    std::size_t count{0};                 // Переменная-счетчик;
    std::array<double, ar_size> donate{}; // Массив, куда в итоге запишутся только числа;
    std::string token{};                  // Объект строки для ввода строки из чисел и некорректного ввода;

    std::println("Введите {} значений (для выхода q):", ar_size);

    while (count < ar_size && std::getline(std::cin, token))    // Проверка на свободное место в массиве и ввод строки;
    {
        if (token == "q" || token == "Q") // Проверка на символ выхода из программы;
        {
            break;
        }

        double value{0.0};
        const char* begin{token.data()};                // Указатель на первый символ строки. Сначала узнаем где начало строки;
        const char* end{token.data() + token.size()};   // Указатель на последний символ строки. token.data() + token.size() - адрес первого символа складывает с размером строки, таким образом узнаем адрес конца строки;

        const auto [ptr, ec] = std::from_chars(begin, end, value); // Функция from_chars() пробегает от begin до end, записывает число в value и возвращает отчет: ptr (адрес символа,12 где остановился) и ec (код ошибки);

        if (ec == std::errc() && ptr == end)            // Если кода ошибки нет, т.е. ввели только значение без других символов (ec == std::errc{}) и строка прочитана до самого конца (ptr == end);
        {
            donate[count] = value;        // Массиву с текущем индексом присвивается значение;
            sum += value;
            ++count;
        }
        else
        {
            std::println("Ошибка: '{}' не является числом. Повторите ввод или введите 'q':", token); // Вывод не числового символа;
        }
    }

        if (count == 0)                   // Если не один сисловое значение не ввели;
        {
            std::println("Не введено ни одного пожертвования.");
            return 0;
        }

        const double average_volume{sum / static_cast<double>(count)}; // Константной переменной присвивается среднее значение;
        std::size_t above_average_count{0};                            // Переменная-счетчик для подсчета среднего значения;

        for (std::size_t i{0}; i < count; ++i)                         // Цикл вывода значений, которые больше среднего значения;
        {
            if (donate[i] > average_volume)
            {
                ++above_average_count;
            }
        }

    std::println("\nСреднее значение: {:.2f}", average_volume);
    std::println("Количество значений больше среднего: {}", above_average_count);
}
*/