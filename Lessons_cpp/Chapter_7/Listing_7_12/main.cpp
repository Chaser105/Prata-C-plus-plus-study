// Стандарт С++11:
/*
#include <iostream>
#include <cmath>

struct polar                // Определение структуры для полярных координат (расстояние и угол в радианах);
{
    double distance;
    double angle;
};

struct rect                 // Определение структуры для прямоугольных (декартовых) координат;
{
    double x;
    double y;
};

polar rect_to_polar(rect xypos);         // Прототип функции, преобразующей прямоугольные координаты в полярные (угол в радианах). Принимает структуру типа rect, возвращает структуру типа polar;
void show_polar(polar dapos);            // Прототип функции, отображающей полярные координаты с переводом угла из радианов в градусы. Принимает структуру типа polar;

int main()
{
    using namespace std;
    rect rplace;
    polar pplace;
    cout << "Введите значения x и y: ";
    while(cin >> rplace.x >> rplace.y)   // Ввод координат, пока не введем любой символ, отличный от числового;
    {
        pplace = rect_to_polar(rplace);  // Вызов функции, которой передается структура типа rect. Возвращает готовую структуру, которая записывается в структуру типа polar;
        show_polar(pplace);              // Вызов функции, которой передается структура типа polar;
        cout << "Введите следующие 2 значения (q для выхода): ";
    }
    cout << "Готово.\n";
}

polar rect_to_polar(rect xypos)          // Определение функции, преобразующей прямоугольные координаты в полярные (угол в радианах). Принимает структуру типа rect, возвращает структуру типа polar;
{
    using namespace std;
    polar answer;                        // Объявление структуры типа polar;
    answer.distance = sqrt(xypos.x * xypos.x + xypos.y * xypos.y);  // Вычисление расстояния;
    answer.angle = atan2(xypos.y, xypos.x);                           // Вычисление угла (в радианах);
    return answer;
}

void show_polar(polar dapos)             // Определение функции, отображающей полярные координаты (с переводом угла в градусы). Принимает структуру типа polar;
{
    using namespace std;
    const double Rad_to_deg = 57.29577951;
    cout << "расстояние = " << dapos.distance;
    cout << " , угол = " << dapos.angle * Rad_to_deg;
    cout << " градусов\n";
}
*/


// Стандарт С++20

#include <charconv>
#include <cmath>
#include <cstdlib>
#include <format>
#include <iostream>
#include <numbers>
#include <string>
#include <string_view>
#include <variant>

namespace
{
    // Вспомогательный шаблон для удобного паттерн-матчинга std::variant (стандартная идиома C++17/20)
    template <class... Ts>
    struct Overloaded : Ts...
    {
        using Ts::operator()...;
    };

    template <class... Ts>
    Overloaded(Ts...) -> Overloaded<Ts...>;
}

namespace geometry
{
    struct Polar
    {
        double distance{};
        double angle{};

        auto operator<=>(const Polar&) const = default;
    };

    struct Rect
    {
        double x{};
        double y{};

        auto operator<=>(const Rect&) const = default;
    };

    [[nodiscard]] Polar rect_to_polar(Rect point) noexcept
    {
        return {
            .distance = std::hypot(point.x, point.y),
            .angle = std::atan2(point.y, point.x)
        };
    }

    [[nodiscard]] constexpr double to_degrees(double radians) noexcept
    {
        return radians * (180.0 / std::numbers::pi);
    }
} // namespace geometry

namespace cli
{
    struct QuitCommand {};
    struct ParseError
    {
        std::string_view reason; // Понятная причина ошибки для логов или пользователя
    };

    using InputEvent = std::variant<geometry::Rect, QuitCommand, ParseError>;

    [[nodiscard]] constexpr std::string_view trim_left(std::string_view sv) noexcept
    {
        const auto pos = sv.find_first_not_of(" \t\r\n");
        return (pos == std::string_view::npos) ? std::string_view{} : sv.substr(pos);
    }

    [[nodiscard]] constexpr std::string_view trim(std::string_view sv) noexcept
    {
        sv = trim_left(sv);
        const auto pos = sv.find_last_not_of(" \t\r\n");
        return (pos == std::string_view::npos) ? std::string_view{} : sv.substr(0, pos + 1);
    }

    // Zero-allocation парсер: 0 выделений памяти в куче, не зависит от системной локали, noexcept
    [[nodiscard]] InputEvent parse_input(std::string_view raw_line) noexcept
    {
        const std::string_view line = trim(raw_line);
        if (line.empty())
        {
            return ParseError{"пустая строка"};
        }

        if (line == "q" || line == "Q")
        {
            return QuitCommand{};
        }

        geometry::Rect point{};
        const char* const end = line.data() + line.size();

        // 1. Парсим координату X
        const auto [ptr1, err1] = std::from_chars(line.data(), end, point.x);
        if (err1 != std::errc{})
        {
            return ParseError{"некорректное число X или переполнение"};
        }

        // 2. Между X и Y обязан быть минимум один пробельный символ (защита от "10abc")
        std::string_view rest(ptr1, end);
        if (rest.empty() || (rest.front() != ' ' && rest.front() != '\t'))
        {
            return ParseError{"ожидается пробел между X и Y"};
        }

        rest = trim_left(rest);
        const char* const rest_end = rest.data() + rest.size();

        // 3. Парсим координату Y
        const auto [ptr2, err2] = std::from_chars(rest.data(), rest_end, point.y);
        if (err2 != std::errc{})
        {
            return ParseError{"некорректное число Y или переполнение"};
        }

        // 4. Проверяем, что после Y не осталось лишних символов (trim уже убрал пробелы в конце)
        if (ptr2 != rest_end)
        {
            return ParseError{"лишние символы после второго числа"};
        }

        // 5. Защита от NaN и бесконечности (inf)
        if (!std::isfinite(point.x) || !std::isfinite(point.y))
        {
            return ParseError{"координаты должны быть конечными числами"};
        }

        return point;
    }
} // namespace cli

int main()
{
    std::cout << "Введите x и y через пробел (или q для выхода): ";

    bool running = true;
    for (std::string line; running && std::getline(std::cin, line); )  // Объявление в цикле объекта строки. Если флаг в состоянии true, строку удачно считали и не достигли конца файла (EOF), блок операторов цикла выполнится;
    {
        const cli::InputEvent event = cli::parse_input(line);             // Вызов функции для корректного ввода значения, которой передается объект строки. cli::parse_input() - функция принадлежит пространству имен с именем cli. Функция возвращает одну из состояний структуры InputEvent - Rect, QuitCommand, ParseError, которая записывается переменной структуре типа InputEvent. Переменная типа структуры защищена от любого случайного изменения;

        // Исчерпывающий обработчик всех состояний: если добавить новое состояние в variant, компилятор не соберет проект, пока его не обработают здесь;
        std::visit(Overloaded // Overloaded объединяет 3 лямбда-функции (под каждый возможный тип: QuitCommand, Rect, ParseError). std::visit проверяет, какой именно тип сейчас хранит переменная event, и вызывает соответствующую лямбда-функцию;
        {
            [&running](cli::QuitCommand)
            {
                running = false;
            },

            [](geometry::Rect point)
            {
                const geometry::Polar polar = geometry::rect_to_polar(point);
                std::cout << std::format("расстояние = {:.2f}, угол = {:.2f} градусов\n",
                                         polar.distance, geometry::to_degrees(polar.angle));
            },

            [](cli::ParseError error)
            {
                std::cout << std::format("Ошибка ввода ({}). Введите два числа (например: 3 4) или q.\n",
                                         error.reason);
            }
        }, event);

        if (running)
        {
            std::cout << "Введите следующие 2 значения (q для выхода): ";
        }
    }

    // Проверка аппаратных ошибок потоков ввода/вывода (например, обрыв пайпа или полный диск)
    if (std::cin.bad() || !std::cout)
    {
        std::cerr << "Критическая ошибка ввода-вывода.\n";
        return EXIT_FAILURE;
    }

    std::cout << "Готово.\n";
    return EXIT_SUCCESS;
}



// Стандарт C++23
/*
#include <cmath>
#include <iostream>
#include <numbers>
#include <print>
#include <sstream>
#include <string>

struct Polar
{
    double distance{};
    double angle{};
};

struct Rect
{
    double x{};
    double y{};
};

[[nodiscard]] Polar rect_to_polar(Rect xypos) noexcept
{
    return {
        .distance = std::hypot(xypos.x, xypos.y),
        .angle = std::atan2(xypos.y, xypos.x)
    };
}

void show_polar(Polar dapos)
{
    constexpr double rad_to_deg = 180.0 / std::numbers::pi;
    std::println("расстояние = {:.2f}, угол = {:.2f} градусов",
                 dapos.distance, dapos.angle * rad_to_deg);
}

int main()
{
    std::string line;
    std::print("Введите x и y через пробел (или q для выхода): ");

    while (std::getline(std::cin, line))
    {
        std::istringstream iss(line);
        Rect rplace;
        char extra{};

        // 1. Проверяем, введены ли ровно два числа без мусора после них
        if ((iss >> rplace.x >> rplace.y) && !(iss >> extra))
        {
            const Polar pplace = rect_to_polar(rplace);
            show_polar(pplace);
        }
        else
        {
            // 2. Если числа не считались, сбрасываем состояние потока и проверяем команду выхода
            iss.clear();
            iss.str(line);

            std::string cmd;
            if ((iss >> cmd) && (cmd == "q" || cmd == "Q") && !(iss >> extra))
                break;

            std::println("Ошибка ввода. Введите ровно два числа (например: 3 4) или q.");
        }

        std::print("Введите следующие 2 значения (q для выхода): ");
    }

    std::println("Готово.");
    return 0;
}
*/


