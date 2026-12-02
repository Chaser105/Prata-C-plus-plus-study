// Стандарт С++20

#include <iostream>
#include <format>
#include <vector>
#include <cstdint>
#include <string>

namespace
{
    struct Car
    {
        std::string manufacturer{};
        std::uint16_t made_year{0};
    };
}

int main()
{
    std::uint32_t car_catalog{0};

    std::cout << "Сколько автомобилей поместить в каталог: ";
    std::cin >> car_catalog;

    std::vector<Car> cars(car_catalog);

    for (std::uint32_t number{0}; auto& car : cars)
    {

        std::cout << std::format("Автомобиль #{}:\nВведите производителя: ", ++number);
        std::getline(std::cin >> std::ws, car.manufacturer);

        std::cout << "Укажите год выпуска: ";
        std::cin >> car.made_year;
    }

    std::cout << "Вот ваша коллекция:\n";
    for (const auto& car : cars)
        std::cout << std::format("{} {}\n", car.made_year, car.manufacturer);
}



// Стандарт С++23/С++26
/*
#include <iostream>
#include <print>
#include <vector>
#include <cstdint>
#include <string>

namespace
{
    struct Car
    {
        std::string manufacturer{};
        std::uint16_t made_year{0};
    };
}

int main()
{
    std::uint32_t car_catalog{0};

    std::print("Сколько автомобилей поместить в каталог: ");
    std::cin >> car_catalog;

    std::vector<Car> cars(car_catalog);

    for (std::uint32_t number{0}; auto& car : cars)
    {
        std::print("Автомобиль #{}:\nВведите производителя: ", ++number);
        std::getline(std::cin >> std::ws, car.manufacturer);

        std::print("Укажите год выпуска: ");
        std::cin >> car.made_year;
    }

    std::println("Вот ваша коллекция:");
    for (const auto& car : cars)
        std::println("{} {}", car.made_year, car.manufacturer);
}
*/