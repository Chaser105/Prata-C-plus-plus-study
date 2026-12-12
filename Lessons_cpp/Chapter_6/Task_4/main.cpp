// Стандарт С++20
/*
#include <iostream>
#include <format>
#include <string_view>
#include <cstddef>
#include <array>

namespace
{
    struct Bop                                      // Определение структуры типа Bop;
    {
        std::string_view fullname{};
        std::string_view title{};
        std::string_view bop_name{};
        std::size_t preference{0};
    };

    constexpr std::size_t register_size{5};
    constexpr std::array<Bop, register_size> Employee_Register      // Инициализация массива структур строковыми литералами и значениями;
    {{
        {"Петр Сидоров", "слесарь", "Сидр", 0},
        {"Василий Иванов", "электронщик", "Вася",1},
        {"Ипполит Безымяный", "инженер", "Голова",2},
        {"Иван Иванов", "программист", "ИИ",2},
        {"Гельмунт Штольцман", "директор", "Изя",0}
    }};

    void show_menu()
    {
        std::cout << "Выберите категорию для отображения работников:\n";
        std::cout << std::format(
            "{:<30}{}\n"
            "{:<30}{}\n"
            "q. Выход\n\n",
            "a. Отображать по имени", "b. Отображать по должности",
            "c. Отображать по прозвищу", "d. Отображать по предпочтению");
    }
}

int main()
{
    char key{};
    show_menu();                        // Вызов функции для отображения меню;
    std::cout << "Ваш выбор: ";

    while (std::cin >> key)
    {
        if (key == 'q' || key == 'Q')   // Цикл будет продолжаться пока не введем символ 'q' или 'Q';
        {
            break;
        }

        switch (key)
        {
            case 'A':
            case 'a':
                for (const auto& emp : Employee_Register)           // Константная ссылка автоматического типа (определится тип Bop), получает ссылку с каждым циклом на очередной элемент массива структур типа Bop;
                {
                    std::cout << std::format("{}\n", emp.fullname);    // Переменная с помощью операции доступа к полю структуры (.) получает доступ к полю fullname, которое накладывает взгляд на строковый литерал в памяти (в сегменте константных данных (памяти только для чтения / .rodata));
                }
                break;                                                        // Выход из оператора выбора switch;

            case 'B':
            case 'b':
                for (const auto& emp : Employee_Register)           // Константная ссылка автоматического типа (определится тип Bop), получает ссылку с каждым циклом на очередной элемент массива структур типа Bop;
                {
                    std::cout << std::format("{}\n", emp.title);       // Переменная с помощью операции доступа к полю структуры (.) получает доступ к полю title, которое накладывает взгляд на строковый литерал в памяти (в сегменте константных данных (памяти только для чтения / .rodata));
                }
                break;                                                        // Выход из оператора выбора switch;

            case 'C':
            case 'c':
                for (const auto& emp : Employee_Register)           // Константная ссылка автоматического типа (определится тип Bop), получает ссылку с каждым циклом на очередной элемент массива структур типа Bop;
                {
                    std::cout << std::format("{}\n", emp.bop_name);    // Переменная с помощью операции доступа к полю структуры (.) получает доступ к полю bop_name, которое накладывает взгляд на строковый литерал в памяти (в сегменте константных данных (памяти только для чтения / .rodata));
                }
                break;                                                        // Выход из оператора выбора switch;

            case 'D':
            case 'd':
                for (const auto& emp : Employee_Register)           // Константная ссылка автоматического типа (определится тип Bop), получает ссылку с каждым циклом на очередной элемент массива структур типа Bop;
                {
                    switch (emp.preference)                                   // Константная ссылка с помощью оператора прямого доступа (.) обращается к полю preference текущего элемента массива, и по его значению оператор выбора switch переходит к нужной ветке;
                    {
                        case 0: std::cout << std::format("{}\n", emp.fullname); break;
                        case 1: std::cout << std::format("{}\n", emp.title);    break;
                        case 2: std::cout << std::format("{}\n", emp.bop_name); break;
                        default: break;                                       // В случае если отсутствует значение в какой-либо ветке, произойдет выход из оператора выбора switch;
                    }
                }
                break;                                                        // Выход из оператора выбора switch;

            default: std::cout << "Ошибка! Повторите ввод: ";
                continue;
        }

        std::cout << "\nСледующий выбор: ";
    }
    std::cout << "До свидания!\n";
}
*/


// Стандарт C++23 / C++26

#include <array>
#include <iostream>
#include <print>
#include <string_view>

namespace
{
    enum class Preference                                       // enum class - строго типизированное значение с областью видимости. Preference - перечислимый тип. В фигурных скобках содержатся перечислители (константы со значениями от 0 до 2 по порядку с самого верха);
    {
        fullname,                                               // Перечислитель 0;
        title,                                                  // Перечислитель 1;
        bop_name                                                // Перечислитель 2;
    };

    struct Bop                                                  // Определение структуры типа Bop;
    {
        std::string_view fullname{};
        std::string_view title{};
        std::string_view bop_name{};
        Preference preference{Preference::fullname};            // Поле структуры типа Bop, представляющее собой переменную перечислимого типа Preference. {Preference::fullname} — по умолчанию инициализируется перечислителем fullname (хранится в памяти как 0). По смыслу аналогично std::int32_t preference{0};
    };

    constexpr std::array<Bop, 5> Employee_Register              // Инициализация массива структур строковыми литералами и перечислителями Preference (доступ к ним через оператор области видимости ::);
    {{
        {"Петр Сидоров",      "слесарь",     "Сидр",   Preference::fullname},
        {"Василий Иванов",    "электронщик", "Вася",   Preference::title},
        {"Ипполит Безымяный", "инженер",     "Голова", Preference::bop_name},
        {"Иван Иванов",       "программист", "ИИ",     Preference::bop_name},
        {"Гельмунт Штольцман","директор",    "Изя",    Preference::fullname}
    }};

    void show_menu()
    {
        std::println("Выберите категорию для отображения работников:\n"
                     "{:<30}{}\n"
                     "{:<30}{}\n"
                     "q. Выход\n",
                     "a. Отображать по имени",    "b. Отображать по должности",
                     "c. Отображать по прозвищу", "d. Отображать по предпочтению");
    }

    constexpr std::string_view select_field(const Bop& emp, Preference mode) noexcept // Функция времени компиляции (constexpr), не выбрасывающая исключений (noexcept). Принимает константную ссылку на одну структуру Bop (emp) и режим выбора (mode), а возвращает взгляд (std::string_view) на строку из выбранного поля структуры;
       {
            switch (mode)                                                             // Оператор выбора switch проверяет значение режима mode, переданного при вызове функции;
            {
                case Preference::fullname: return emp.fullname;                       // Если режим равен перечислителю fullname (доступ через оператор области видимости ::), функция возвращает взгляд на строковый литерал из поля emp.fullname;
                case Preference::title:    return emp.title;                          // Если режим равен title — возвращает взгляд на должность (emp.title);
                case Preference::bop_name: return emp.bop_name;                       // Если режим равен bop_name — возвращает взгляд на прозвище (emp.bop_name);
            }
            return emp.fullname;                                                      // Страховочный возврат по умолчанию на случай, если в mode передали некорректное значение;
       }
}

int main()
{
    show_menu();                                                                              // Вызов функции для отображения меню;
    std::print("Ваш выбор: ");

    char key{};
    while (std::cin >> key && key != 'q' && key != 'Q')                                       // Цикл будет продолжаться пока не введем символ 'q' или 'Q';
    {
        switch (key)
        {
            case 'A':
            case 'a':
                for (const auto& emp : Employee_Register)                           // Константная ссылка автоматического типа (определится тип Bop), получает ссылку с каждым циклом на очередной элемент массива структур типа Bop;
                {
                    std::println("{}", select_field(emp, Preference::fullname));  // Вызов функции select_field(), которой передается константная ссылка на одну структуру emp и перечислитель fullname перечислимого типа Preference. Функция возвращает взгляд (std::string_view) на строковый литерал выбранного поля, а функция std::println() выводит его на экран;
                }
                break;                                                                        // Выход из оператора выбора switch;

            case 'B':
            case 'b':
                for (const auto& emp : Employee_Register)                           // Константная ссылка автоматического типа (определится тип Bop), получает ссылку с каждым циклом на очередной элемент массива структур типа Bop;
                {
                    std::println("{}", select_field(emp, Preference::title));     // Вызов функции select_field(), которой передается константная ссылка на одну структуру emp и перечислитель title перечислимого типа Preference. Функция возвращает взгляд (std::string_view) на строковый литерал выбранного поля, а функция std::println() выводит его на экран;
                }
                break;                                                                        // Выход из оператора выбора switch;

            case 'C':
            case 'c':
                for (const auto& emp : Employee_Register)                           // Константная ссылка автоматического типа (определится тип Bop), получает ссылку с каждым циклом на очередной элемент массива структур типа Bop;
                {
                    std::println("{}", select_field(emp, Preference::bop_name));  // Вызов функции select_field(), которой передается константная ссылка на одну структуру emp и перечислитель bop_name перечислимого типа Preference. Функция возвращает взгляд (std::string_view) на строковый литерал выбранного поля, а функция std::println() выводит его на экран;
                }
                break;                                                                        // Выход из оператора выбора switch;

            case 'D':
            case 'd':
                for (const auto& emp : Employee_Register)                           // Константная ссылка автоматического типа (определится тип Bop), получает ссылку с каждым циклом на очередной элемент массива структур типа Bop;
                {
                    std::println("{}", select_field(emp, emp.preference));             // Вызов функции select_field(), которой передается константная ссылка на структуру emp и значение её поля preference (полученное через оператор прямого доступа .). Функция возвращает взгляд (std::string_view) на строковый литерал выбранного поля, а функция std::println() выводит его на экран;
                }
                break;                                                                        // Выход из оператора выбора switch;

            default:
                std::print("Ошибка! Повторите ввод: ");
                continue;
        }

        std::print("\nСледующий выбор: ");
    }

    std::println("До свидания!");
}
