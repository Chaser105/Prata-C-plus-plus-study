// Стандарт С++20

#include <iostream>
#include <format>
#include <cstdint>

int main()
{
    double profit_Daphne{100.0};
    double profit_Cleo{100.0};
    std::int16_t years{0};
    double perc_day{5.0};

    while (profit_Cleo <= profit_Daphne)    // Определение цикла while. В ходе выполнения цикла, когда значение переменной profit_Cleo станет больше (или равно) значению переменной profit_Daphne, цикл завершится;
    {
        profit_Daphne += 10;
        profit_Cleo+= profit_Cleo / 100.0 * perc_day;
        years++;

        std::cout << std::format("{} год. Дафна: ${:.2f}\t\tКлео: ${:.2f}\n", years, profit_Daphne, profit_Cleo);
    }
    std::cout << std::format("\nЧерез {} лет прибыль Клео ${:.2f} превысит прибыль Дафны ${:.2f}.\n", years, profit_Cleo, profit_Daphne);
}



// Стандарт С++23/С++26
/*
#include <print>
#include <cstdint>

int main()
{
    double profit_Daphne{100.0};
    double profit_Cleo{100.0};
    std::int16_t years{0};
    double perc_day{5.0};

    while (profit_Cleo <= profit_Daphne)   // Определение цикла while. В ходе выполнения цикла, когда значение переменной profit_Cleo станет больше (или равно) значению переменной profit_Daphne, цикл завершится;
    {
        profit_Daphne += 10;
        profit_Cleo+= profit_Cleo / 100.0 * perc_day;
        years++;

        std::println("{} год. Дафна: ${:.2f}\t\tКлео: ${:.2f}", years, profit_Daphne, profit_Cleo);
    }
    std::println("\nЧерез {} лет прибыль Клео ${:.2f} превысит прибыль Дафны ${:.2f}.", years, profit_Cleo, profit_Daphne);
}
*/