// Стандарт С++20
/*
#include <iostream>
#include <format>
#include <vector>                            // Подключение заголовочного файла для работы с динамическим контейнером std::vector (выделение памяти в куче с автоматическим управлением);
#include <string>
#include <cstddef>
#include <charconv>                          // Подключение заголовочного файла, где определены функции std::from_chars и std::errc;

namespace
{
    constexpr double grand_donate{10000.0};

    struct SPIP                             // Определение структуры типа SPIP;
    {
        std::string maecenas_name{};        // Поле - имя мецената;
        double donate{0.0};                 // Поле - пожертвование мецената;
    };

    template <typename T> T data_entry()    // Определение шаблонной функции. typename T - универсальный шаблон с именем T. T data_entry() - функция возвращает тот тип, который был дан при вызове функции;
    {
        std::string input{};
        T value{};                          // Объявление переменной, которой присвоится тип, который был дан при вызове функции;
        while (std::getline(std::cin, input))
        {
            const char* begin{input.data()};                // Указатель на первый символ строки. Сначала узнаем где начало строки;
            const char* end{input.data() + input.size()};   // Указатель на последний символ строки. input.data() + input.size() - адрес первого символа складывает с размером строки, таким образом узнаем адрес конца строки (адрес ячейки в памяти, идущей сразу за строкой);

            const auto[ptr, ec] = std::from_chars(begin, end, value); // Функция from_chars() пробегает от begin до end, записывает число в value и возвращает отчет: ptr (адрес символа, где остановился) и ec (код ошибки);

            if (ec == std::errc() && ptr == end && value >= T{0})     // Если кода ошибки нет, т.е. ввели только значение без других символов (ec == std::errc{}), строка прочитана до самого конца (ptr == end) и значение типа T (тип задан при вызове функции) не меньше нуля;
            {
                return value;               // Функция возвращает преобразованную строку в значение;
            }

            std::cout << "Ошибка! Повторите ввод: ";
        }
        return T{0};                         // Функция возвращает значение ноль типа T (тип задан при вызове функции);
    }

}

int main()
{
    std::cout << "Введите количество меценатов (для выхода 0): ";

    const auto patrons_member = data_entry<std::size_t>();  // Вызов функции, для преобразования строки в виде чисел в само числовое значение, которое при вызове передает тип std::size_t и возвращает константной переменной автоматического типа (определится тип unsigned long) готовое значение;

    if (patrons_member == 0)
    {
        std::cout << "Программа завершена.\n";
        return 0;
    }

    std::vector<SPIP> patrons(patrons_member);                         // Объявление объекта patrons класса vector типа массива структур SPIP, которое содержит введенное количество структур. Память выделяется в куче;

    std::cout << "Введите имена меценатов\n";
    std::size_t field_count{0};                                        // Переменная-счетчик на случай если необходимо досрочно прекратить ввод;
    for (auto& patron : patrons)                                 // Инициализация ссылки на структуру типа SPIP, которой записывется текущий адрес структуры;
    {
        std::cout << "Введите имя мецената (для выхода нажмите q): ";
        std::getline(std::cin, patron.maecenas_name);            // Полю maecenas_name структуры patron с помощью операции доступа (.) записывается имя мецената;

        if (patron.maecenas_name == "q" || patron.maecenas_name == "Q")// Если ввели Q, досрочно заканчивается заполнение массива структур;
        {
            break;                                                     // Выход из цикла;
        }

        std::cout << "Введите сумму пожертвования: ";
        patron.donate = data_entry<double>();                          // Вызов функции для ввода суммы пожертвования, которая передает тип double. Функция возвращает значение типа double, которое присваивается полю donate переменной patron типа структуры SPIP;
        ++field_count;
    }
    patrons.resize(field_count);                                       // При помощи метода .resize() класса std::vector(), динамический массив структур в динамической памяти обрезает незадействованную область. (field_count) - означает сколько необходимо оставить;

    std::cout << "Grand patrons:\n";
    bool has_grand{false};                                             // Инициализация флага, которому присваивается значение false;

    for (const auto& patron : patrons)                      // Инициализация константной ссылки на структуру типа SPIP, которой записывется текущий адрес структуры;
    {
        if (patron.donate >= grand_donate)                             // Если сумма пожертвования больше и равна константе, выведется сообщение с именем мецената и суммы;
        {
            std::cout << std::format("{} {:.2f}.\n", patron.maecenas_name, patron.donate);
            has_grand = true;                                          // Флаг получает значение true, означающее, что минимум один меценат, пожертвовавший больше значения константы есть;
        }
    }

    if (!has_grand)                                                    // Если флаг true, то при применении логического оператора НЕ, переходит в состояние false и оператор условия пропустится. Если флаг false, перейдет в состояние true и выведется сообщение;
    {
        std::cout << "Таких в спиcках нет.\n";
    }

    std::cout << "Patrons:\n";
    bool has_patrons{false};                                           // Инициализация флага, которому присваивается значение false;

    for (const auto& patron : patrons)                      // Инициализация константной ссылки на структуру типа SPIP, которой записывется текущий адрес структуры;
    {
        if (patron.donate < grand_donate)                              // Если сумма пожертвования меньше константы, выведется сообщение с именем мецената и суммы;
        {
            std::cout << std::format("{} {:.2f}.\n", patron.maecenas_name, patron.donate);
            has_patrons = true;                                        // Флаг получает значение true, означающее, что минимум один меценат, пожертвовавший меньше значения константы есть;
        }
    }

    if (!has_patrons)                                                  // Если флаг true, то при применении логического оператора НЕ, переходит в состояние false и оператор условия пропустится. Если флаг false, перейдет в состояние true и выведется сообщение;
    {
        std::cout << "Таких в спиcках нет.\n";
    }
}
*/


// Стандарт С++23/С++26

#include <algorithm>
#include <charconv>
#include <concepts>
#include <cstddef>
#include <iostream>
#include <optional>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>                       // Подключение заголовочного файла для работы с динамическим контейнером std::vector (выделение памяти в куче с автоматическим управлением);

namespace
{
    constexpr double kGrandDonateThreshold{10'000.0}; // Разделитель разрядов (C++14).

    struct Patron                       // Определение структуры типа Patron;
    {
        std::string name{};             // Поле - имя мецената;
        double donation{0.0};           // Поле - пожертвование мецената;
    };

    // Ограничиваем шаблон только числовыми типами (целыми и дробными):
    template <typename T>                                       // Определение шаблонной функции. typename T - универсальный шаблон с именем T;
        requires (std::integral<T> || std::floating_point<T>)   // Квалификатор requires ставит условие для компилятора, чтобы функция из шаблона скомпилировалась если выполнятся одно из условий, которые описаны в скобках. std::integral<T> - проверка если при вызове функции введен целочисленный тип. std::floating_point<T> - проверка если при вызове функции введен тип с плавающей точкой. Если одно из условий выполнится функция скомпилируется;
    std::optional<T> read_non_negative(std::string_view prompt) // Определение функции. Функция принимает взгляд на строковый литерал, в виде приглашения к вводу и возвращает опциональный тип std::optional<T> с двумя полями - значение типа Т, т.е. какой тип передавался в функцию и флаг (например, 5 и флаг true, либо пустоту std::nullopt с флагом false);
    {
        std::string line{};
        while (true)
        {
            std::print("{}", prompt);
            if (!std::getline(std::cin, line))
            {
                return std::nullopt; // Поток ввода закрыт (EOF)
            }

            T value{};
            const auto [ptr, ec] = std::from_chars(line.data(), line.data() + line.size(), value);

            if (ec == std::errc{} && ptr == line.data() + line.size() && value >= T{0})
            {
                return value;
            }

            std::println("Ошибка! Введите корректное неотрицательное число.");
        }
    }

    // Единая функция вывода категории через диапазоны (без дублирования циклов и флагов)
    template <typename Predicate>
    void print_category(std::string_view title, const std::vector<Patron>& patrons, Predicate pred)
    {
        std::println("\n{}:", title);
        auto filtered = patrons | std::views::filter(pred);

        if (std::ranges::empty(filtered))
        {
            std::println("none");
            return;
        }

        for (const auto& patron : filtered)
        {
            std::println("{} — ${:.2f}", patron.name, patron.donation);
        }
    }
}

int main()
{
    const auto count = read_non_negative<std::size_t>("Введите количество меценатов (0 для выхода): "); // Функция возвращает только неотрицательные значения. Передается в функцию тип std::size_t и вернется структура из 2 полей (значение и флаг) std::optional<unsigned long>, внутри которой лежит либо само значение с флагом true, либо пустое состояние std::nullopt (флаг наличия значения равен false, читать данные нельзя). Присвоится константной переменной автоматического типа (определится std::optional<unsigned long>);
    if (!count || *count == 0)          // !count - смотрит на флаг структуры std::optional, если флаг true, произойдет инвертирование из-за логического оператора НЕ, если false, когда функция вернула конец файла или не удалось вернуть значение (std::nullopt), флаг инвертируется в true. *count == 0 - получаем доступ к полю, где содержится значение, если будет 0, то блок операторов условия if выполнится;
    {
        std::println("Программа завершена.");
        return 0;                       // Программа успешно завершится;
    }

    std::vector<Patron> patrons;
    patrons.reserve(*count); // Резервируем память без создания пустых объектов (не нужен resize!)

    for (std::size_t i{0}; i < *count; ++i)
    {
        std::print("Введите имя мецената #{} (или 'q' для завершения): ", i + 1);
        std::string name{};
        if (!std::getline(std::cin, name) || name == "q" || name == "Q")
            break;

        const auto donation = read_non_negative<double>("Введите сумму пожертвования: ");
        if (!donation)
            break;

        patrons.emplace_back(std::move(name), *donation); // Конструируем элемент прямо в векторе
    }

    print_category("Grand Patrons", patrons, [](const Patron& p) { return p.donation >= kGrandDonateThreshold; });
    print_category("Patrons",       patrons, [](const Patron& p) { return p.donation <  kGrandDonateThreshold; });
}
