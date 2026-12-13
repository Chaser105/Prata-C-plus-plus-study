// Стандарт С++20
/*
#include <iostream>
#include <format>
#include <string>
#include <charconv>                                      // Подключение заголовочного файла, где определены функции std::from_chars и std::errc;

int main()
{
    constexpr double range_tax_1{0.1};
    constexpr double range_tax_2{0.15};
    constexpr double range_tax_3{0.2};

    constexpr double range_salary_1{5000.0};
    constexpr double range_salary_2{15000.0};
    constexpr double range_salary_3{35000.0};

    std::string salary{};

    std::cout << "Введи сумму полученной зарплаты (q для выхода): ";

    while (std::getline(std::cin, salary) && salary != "q" && salary != "Q")
    {
        double value{0.0};
        const char* begin{salary.data()};                   // Указатель на первый символ строки. Сначала узнаем где начало строки;
        const char* end{salary.data() + salary.size()};     // Указатель на последний символ строки. salary.data() + salary.size() - адрес первого символа складывает с размером строки, таким образом узнаем адрес конца строки (адрес символа конца строки \0);

        const auto [ptr, ec] = std::from_chars(begin, end, value);   // Функция from_chars() пробегает от begin до end, записывает число в value и возвращает отчет: ptr (адрес символа, где остановился) и ec (код ошибки);

        if (ec == std::errc() && ptr == end && value >= 0)  // Если кода ошибки нет, т.е. ввели только значение без других символов (ec == std::errc{}) и строка прочитана до самого конца (ptr == end);
        {
            double tax{0.0};

            if (value <= range_salary_1)
            {
                tax = 0.0;
            }
            else if (value > range_salary_1 && value <= range_salary_2)
            {
                tax = (value - range_salary_1) * range_tax_1;
            }
            else if (value > range_salary_2 && value <= range_salary_3)
            {
                tax = 10000.0 * range_tax_1 + (value - range_salary_2) * range_tax_2;
            }
            else
            {
                tax = 10000.0 * range_tax_1 + 20000.0 * range_tax_2 + (value - range_salary_3) * range_tax_3;
            }

            std::cout << std::format("Сумма к уплате налога составляет: {:.2f} тварпов.\n", tax);
            std::cout << "Введите следующую сумму зарплаты: ";
        }
        else
        {
            std::cout << "Ошибка! Повторите ввод: ";
        }
    }

    std::cout << "Программа завершена.\n";
}
*/


// Стандарт С++23/С++26

#include <algorithm>                    // Подключение заголовочной файла, где определена функция std::min(), которая между значениями определяет минимальное значение;
#include <array>
#include <charconv>                     // Подключение заголовочного файла, где определены функции std::from_chars и std::errc;
#include <iostream>
#include <limits>                       // Подключение заголовочного файла, в котором определены предельные диапазоны целочисленных типов и типов с плавающей точкой;
#include <optional>                     // Подключение заголовочного файла, где определен класс-контейнер std::optional, хранящий само значение и флаг его наличия (присутствует значение или контейнер пуст);
#include <print>
#include <string>
#include <string_view>

// Оборачиваем всё, что относится только к этому файлу, в анонимное пространство имён
namespace
{

    struct TaxBracket                                             // Определение структуры типа TaxBracket;
    {
        double width;                                             // Поле для суммы зарплаты, с которой берется опредленный процент;
        double rate;                                              // Поле налоговая ставка для этой суммы (например, 0.10)
    };

    constexpr std::array<TaxBracket, 4> NEUTRONIA_TAX_TABLE // Массив из 4 ступеней налога, собранный на этапе компиляции
    {{
        {5000.0,  0.00}, // Первые 5000 — налог 0%
        {10000.0, 0.10}, // Следующие 10000 — налог 10%
        {20000.0, 0.15}, // Следующие 20000 — налог 15%
        {std::numeric_limits<double>::max(), 0.20} // Весь остаток до максимума, определенный функцией max() типа double (свыше 35000) — налог 20%
    }};


    std::optional<double> parse_salary(std::string_view input)    // Определение функции, которая принимает взгляд на введенную строку и возрващает контейнер, где содержится типа double;
    {
        double value{0.0};
        const char* begin{input.data()};                          // Указатель на первый символ строки. Сначала узнаем где начало строки;
        const char* end{input.data() + input.size()};             // Указатель на последний символ строки. input.data() + input.size() - адрес первого символа складывает с размером строки, таким образом узнаем адрес конца строки (адрес первого символа следующей строки);

        const auto [ptr, ec] = std::from_chars(begin, end, value); // Функция from_chars() пробегает от begin до end, записывает число в value и возвращает отчет: ptr (адрес символа, где остановился) и ec (код ошибки);

        if (ec == std::errc{} && ptr == end && value >= 0.0)      // Если кода ошибки нет, т.е. ввели только значение без других символов (ec == std::errc{}), строка прочитана до самого конца (ptr == end) и значение не меньше нуля;
        {
            return value;                                      // Функция возвращает значение;
        }
        return std::nullopt;                                   // Фукнция возвращает ничего, вернее мусор, но доступ к нему закрыт;
    }

    constexpr double calculate_tax(double salary)                 // Определение функции для возврата результата налога, которая принимает значение и возвращает значение типа double;
    {
        double total_tax{0.0};                                    // Переменная для общего результата налога;
        double remaining{salary};                                 // Переменная для зарплаты, которую ввели с клавиатуры;

        for (const auto& [width, rate] : NEUTRONIA_TAX_TABLE) // На каждом шаге берём константную ссылку на очередную структуру из массива NEUTRONIA_TAX_TABLE и сразу распаковываем её поля в переменные width и rate.
        {
            if (remaining <= 0.0)                                 // Определение условия if. Если ввденная сумма меньше нуля, то функция calculate_tax() вернет 0.  ....    ;
            {
                break;
            }
            const double taxable_chunk{std::min(remaining, width)}; // Инициализация константной переменной для облагаемой части. std::min(remaining, width) - выбирается минимальное значение, остаток зарплаты или вместимость ступени;
            total_tax += taxable_chunk * rate;                          // Вычисляем налог с текущего куска (taxable_chunk * rate), прибавляем к накопленному налогу total_tax и сохраняем результат обратно в total_tax.
            remaining -= taxable_chunk;                                 // Уменьшаем остаток необработанной зарплаты (remaining = remaining - taxable_chunk).
                                                                        // Это нужно, чтобы "отрезать" уже обложенный налогом кусок и не посчитать его повторно на следующих ступенях.
                                                                        // Пример для salary = 20000:
                                                                        // 1-й круг (ступень 5000):  отрезали 5000  -> remaining стал 15000
                                                                        // 2-й круг (ступень 10000): отрезали 10000 -> remaining стал 5000
                                                                        // 3-й круг (ступень 20000): влезло только 5000 -> remaining стал 0
                                                                        // На 4-м круге сработает условие (remaining <= 0.0) и цикл завершится через break.
        }

        return total_tax;
    }
} // namespace

int main()
{
    std::string line{};
    std::print("Введи сумму полученной зарплаты (или 'q' для выхода): ");

    while (std::getline(std::cin, line) && line != "q" && line != "Q")
    {
        if (const auto salary = parse_salary(line))         // Определение условия if. Инициализация переменной автоматического типа (определится тип std::optional<double>, т.е. контейнер), которой присвоится реезультат работы функции (значение). Функция передает значение в виде введной строки.
        {                                                                    // Если функция parse_salary() вернет значение, блок операторов выполнится, если вернет ничего, условие if примет как false и блок операторов пропустится, выполнится оператор условия else;
            const double tax = calculate_tax(*salary);                       // Инициализация константной переменной, которой присваивается результат работы функции calculate_tax() (значение). Функция calculate_tax() передает значение в результате разыменования из контейнера std::optional;
            std::println("Сумма к уплате налога составляет: {:.2f} тварпов.", tax);
            std::print("Введите следующую сумму зарплаты: ");
        }
        else
        {
            std::print("Ошибка! Введите неотрицательное число (или 'q'): ");
        }
    }

    std::println("Программа завершена.");
}
