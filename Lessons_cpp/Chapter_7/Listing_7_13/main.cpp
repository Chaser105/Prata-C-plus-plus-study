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

void rect_to_polar(const rect* pxy, polar* pda);    // Прототип функции, преобразующей прямоугольные координаты в полярные (угол в радианах). Принимает указатель на константную структуру и указатель на структуру;
void show_polar(const polar* pda);                  // Прототип функции, отображающей полярные координаты с переводом угла из радианов в градусы. Принимает указатель на константную структуру типа polar;

int main()
{
    using namespace std;
    rect rplace;
    polar pplace;
    cout << "Введите значение X и Y: ";
    while(cin >> rplace.x >> rplace.y)              // Корректный ввод координат, пока не введем любой символ или число с символом, отличный от числового;
    {
        rect_to_polar(&rplace, &pplace);            // Вызов функции, которой передаются адреса структур;
        show_polar(&pplace);                        // Вызов функции, которой передается адрес структуры;
        cout << "Введите два следующих числа (q для завершения)";
    }
    cout << "Готово.\n";
    return 0;
}

void rect_to_polar(const rect* pxy, polar* pda)     // Определение функции, преобразующей прямоугольные координаты в полярные (угол в радианах). Принимает указатель на константную структуру и указатель на структуру;
{
    using namespace std;
    pda->distance =
        sqrt(pxy->x * pxy->x + pxy->y * pxy->y);
    pda->angle = atan2(pxy->y, pxy->x);
}

void show_polar(const polar* pda)                   // Определение функции, отображающей полярные координаты с переводом угла из радианов в градусы. Принимает указатель на константную структуру типа polar;
{
    using namespace std;
    const double Rad_to_deg = 57.29577951;
    cout << "расстояние = " << pda->distance;
    cout << ", угол = " << pda->angle * Rad_to_deg;
    cout << " градусов\n";
}
*/


// Стандарт С++20

#include <iostream>
#include <format>
#include <string>
#include <string_view>
#include <cmath>
#include <numbers>

namespace
{
    struct Polar                // Определение структуры для полярных координат (расстояние и угол в радианах);
{
        double distance{};
        double angle{};
};

    struct Rect                 // Определение структуры для прямоугольных (декартовых) координат;
    {
        double x{};
        double y{};
    };

    [[nodiscard]] constexpr std::string_view trim(std::string_view& line_cut) noexcept
    {

    }

    [[nodiscard]] std::string_view parce_input(std::string_view line) noexcept
    {
        std::string_view line = trim(line);
    }
}

int main()
{
    std::cout << "Введите x и y через пробел (или q для выхода): ";

    bool running = true;
    for (std::string line; running == true && std::getline(std::cin, line); )
    {
       line = parce_input(line);
    }
}