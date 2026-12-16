// Стандарт С++20

#include <iostream>
#include <format>
#include <vector>
#include <string>
#include <cstddef>
#include <charconv>
#include <fstream>                           // <--- ДОБАВЛЕНО: для работы с файлом std::ifstream

namespace
{
    constexpr double grand_donate{10000.0};

    struct SPIP
    {
        std::string maecenas_name{};
        double donate{0.0};
    };

    // <--- ИЗМЕНЕНО: добавили параметр (std::istream& in), чтобы читать из файла, а не с клавиатуры
    template <typename T> T data_entry(std::istream& in)
    {
        std::string input{};
        T value{};
        if (std::getline(in, input))         // <--- ИЗМЕНЕНО: вместо while(std::cin) читаем 1 строку из файла
        {
            // Убираем возможный символ '\r' в конце строки, если файл создан в Windows
            if (!input.empty() && input.back() == '\r')
                input.pop_back();

            const char* begin{input.data()};
            const char* end{input.data() + input.size()};

            const auto [ptr, ec] = std::from_chars(begin, end, value);

            if (ec == std::errc() && ptr == end && value >= T{0})
            {
                return value;
            }
        }
        return T{0};                         // Если в файле ошибка или конец — возвращаем 0
    }
}

int main()
{
    // <--- ДОБАВЛЕНО: запрашиваем имя файла и открываем его
    std::cout << "Введите имя файла (для выхода q): ";
    std::string filename{};
    if (!std::getline(std::cin, filename) || filename == "q" || filename == "Q")
    {
        std::cout << "Программа завершена.\n";
        return 0;
    }

    std::ifstream in_file{filename};
    if (!in_file.is_open())
    {
        std::cout << "Ошибка! Не удалось открыть файл.\n";
        return 1;
    }

    // Дальше идёт твой код, только вместо std::cin передаём in_file:
    const auto patrons_member = data_entry<std::size_t>(in_file); // <--- ИЗМЕНЕНО: передали in_file

    if (patrons_member == 0)
    {
        std::cout << "Файл пуст или содержит некорректные данные.\n";
        return 0;
    }

    std::vector<SPIP> patrons(patrons_member);

    std::size_t field_count{0};
    for (auto& patron : patrons)
    {
        // <--- ИЗМЕНЕНО: читаем имя напрямую из файла in_file без вопросов пользователю
        if (!std::getline(in_file, patron.maecenas_name))
        {
            break; // Если строки в файле закончились раньше времени — выходим из цикла
        }

        if (!patron.maecenas_name.empty() && patron.maecenas_name.back() == '\r')
            patron.maecenas_name.pop_back();

        if (patron.maecenas_name.find_first_not_of(" \t\r\n") == std::string::npos)
        {
            break; // Если попалось пустое имя — прекращаем чтение
        }

        patron.donate = data_entry<double>(in_file);              // <--- ИЗМЕНЕНО: передали in_file
        ++field_count;
    }
    patrons.resize(field_count);

    // Весь твой вывод ниже остался без единой правки:
    std::cout << "Grand patrons:\n";
    bool has_grand{false};

    for (const auto& patron : patrons)
    {
        if (patron.donate >= grand_donate)
        {
            std::cout << std::format("{} {:.2f}.\n", patron.maecenas_name, patron.donate);
            has_grand = true;
        }
    }

    if (!has_grand)
    {
        std::cout << "Таких в списках нет.\n";
    }

    std::cout << "Patrons:\n";
    bool has_patrons{false};

    for (const auto& patron : patrons)
    {
        if (patron.donate < grand_donate)
        {
            std::cout << std::format("{} {:.2f}.\n", patron.maecenas_name, patron.donate);
            has_patrons = true;
        }
    }

    if (!has_patrons)
    {
        std::cout << "Таких в списках нет.\n";
    }
}
