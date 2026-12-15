// Стандарт С++20

#include <algorithm>
#include <iostream>
#include <array>
#include <format>
#include <string>
#include <string_view>
#include <cstddef>

#ifdef _WIN32                           // Препроцессор проверяет, определен ли в системе макрос _WIN32. Если да, подключает библириечный файл;
#include <windows.h>                    // Подключение библиотечного файла;
#endif
                                        // Конец блока условной компиляции;

int main()
{

#ifdef _WIN32                           // Препроцессор проверяет, определён ли в системе макрос _WIN32 (сборка под Windows). Если да — оставляет в коде вызовы настройки консоли;
    SetConsoleCP(65001);                // Включаем UTF-8 для ввода русских букв (std::cin);
    SetConsoleOutputCP(65001);          // Включаем UTF-8 для вывода русских букв (std::cout);
#endif
                                        // Конец блока условной компиляции;

    constexpr auto kVowels = std::to_array<std::string_view>      // std::to_array<std::string_view> - массив типа объекта строки, накладывающий взгляд на строковые литералы, размер определяется автоматически. Массив присваивается константной переменной автоматического типа
    ({                                                                            // (определится тип array<string_view, 32>, 32 - количество элементов). Массив вычисляется на этапе компиляции;
    // Английские гласные (включая 'y'/'Y')
    "a", "A", "e", "E", "i", "I", "o", "O", "u", "U", "y", "Y",
    // Русские гласные
    "а", "А", "е", "Е", "ё", "Ё", "и", "И", "о", "О", "у", "У", "ы", "Ы", "э", "Э", "ю", "Ю", "я", "Я"
    });

    constexpr auto kConsonants = std::to_array<std::string_view>  // std::to_array<std::string_view> - массив типа объекта строки, накладывающий взгляд на строковые литералы, размер определяется автоматически. Массив присваивается константной переменной автоматического типа
    ({                                                                            // (определится тип array<string_view, 32>, 32 - количество элементов). Массив вычисляется на этапе компиляции;
        // Английские согласные
        "b", "B", "c", "C", "d", "D", "f", "F", "g", "G", "h", "H", "j", "J", "k", "K", "l", "L", "m", "M",
        "n", "N", "p", "P", "q", "Q", "r", "R", "s", "S", "t", "T", "v", "V", "w", "W", "x", "X", "z", "Z",
        // Русские согласные (включая ъ и ь на случай редких/иностранных слов)
        "б", "Б", "в", "В", "г", "Г", "д", "Д", "ж", "Ж", "з", "З", "й", "Й", "к", "К", "л", "Л", "м", "М",
        "н", "Н", "п", "П", "р", "Р", "с", "С", "т", "Т", "ф", "Ф", "х", "Х", "ц", "Ц", "ч", "Ч", "ш", "Ш",
        "щ", "Щ", "ъ", "Ъ", "ь", "Ь"
    });

    std::string word{};
    std::size_t vowels{0};
    std::size_t consonants{0};
    std::size_t others{0};

    std::cout << "Введите текст (q выход):\n";
    while (std::cin >> word && word != "q" && word != "Q")   // Считывание строки до первого пробельного символа. Выход из цикла по нажатию символа q;
    {
        if (std::ranges::any_of(kVowels, [&](std::string_view letter){return word.starts_with(letter);}))           // Определение условия if. Пространство имен диапазона std::ranges применяет функцию any_of(), которая означает - выполняется ли условие хотя бы одного элемента массива. Также функция принимает лямбда-функцию, которая в результате работы выдаст флаг true/false.
        {                                                                                                                      // Если у введенного слова первый символ есть в массиве, вернется true, если нет - false;
            ++vowels;
        }
        else if (std::ranges::any_of(kConsonants, [&](std::string_view letter){return word.starts_with(letter);}))  // Определение условия if. Пространство имен диапазона std::ranges применяет функцию any_of(), которая означает - выполняется ли условие хотя бы одного элемента массива. Также функция принимает лямбда-функцию, которая в результате работы выдаст флаг true/false.
        {                                                                                                                      // Если у введенного слова первый символ есть в массиве, вернется true, если нет - false;
            ++consonants;
        }
        else
        {
            ++others;
        }
    }
    std::cout << std::format("{} гласных, {} согласных, {} остальные символы.\n", vowels, consonants, others);
}


// Вызов функции std::ranges::any_of() для проверки первого символа слова. Функция принимает:
// 1. kConsonants — массив типа std::array<std::string_view, ...>, по которому алгоритм будет бежать по очереди;
// 2. [&](std::string_view letter){ return word.starts_with(letter); } — лямбда-функция (правило проверки для одного элемента массива);
// [&] — список захвата внешних локальных переменных (захватывает из main(), текущее введённое слово word).
// (std::string_view letter) — лямбда принимает по значению взгляд на одну очередную букву из массива.
// { return word.starts_with(letter); } — метод .starts_with() класса std::string проверяет, начинается ли текущее слово word с этой конкретной буквы letter.
// Если совпадает — возвращает true (и any_of() сразу останавливается), иначе — false.




/*
#include <array>
#include <cstddef>
#include <iostream>
#include <print>
#include <ranges>
#include <string>
#include <string_view>

#ifdef _WIN32
#include <windows.h>
#endif

namespace
{
    enum class WordCategory
    {
        Vowel,
        Consonant,
        Other
    };

    // Все гласные EN + RU в одной строке (C++23 string_view::contains работает за один проход)
    constexpr std::string_view kVowels{"aAeEiIoOuUyYаАеЕёЁиИоОуУыЫэЭюЮяЯ"};
    constexpr std::string_view kConsonants{
        "bBcCdDfFgGhHjJkKlLmMnNpPqQrRsStTvVwWxXzZ"
        "бБвВгГдДжЖзЗйЙкКлЛмМнНпПрРсСтТфФхХцЦчЧшШщЩъЪьЬ"
    };

    void init_console_utf8()
    {
#ifdef _WIN32
        SetConsoleCP(65001);
        SetConsoleOutputCP(65001);
#endif
    }

    // Выделяем ровно 1 первую букву UTF-8 из слова (1 байт для латиницы, 2 байта для кириллицы)
    std::string_view first_utf8_char(std::string_view word)
    {
        if (word.empty())
            return {};

        // В UTF-8 если старший бит == 0 (0xxxxxxx), символ занимает 1 байт; если 110xxxxx — 2 байта
        const auto first_byte = static_cast<unsigned char>(word[0]);
        const std::size_t char_len = (first_byte < 0x80) ? 1 : ((first_byte & 0xE0) == 0xC0 ? 2 : 1);

        return word.substr(0, std::min(char_len, word.size()));
    }

    // Чистая бизнес-логика без привязки к std::cin и std::println
    WordCategory classify_word(std::string_view word)
    {
        const std::string_view first = first_utf8_char(word);
        if (first.empty())
            return WordCategory::Other;

        if (kVowels.contains(first))     // Метод contains() из C++23
            return WordCategory::Vowel;

        if (kConsonants.contains(first))
            return WordCategory::Consonant;

        return WordCategory::Other;
    }
}

int main()
{
    init_console_utf8();

    std::size_t vowels{0};
    std::size_t consonants{0};
    std::size_t others{0};

    std::println("Введите текст (q — выход):");
    for (std::string word{}; std::cin >> word && word != "q" && word != "Q"; )
    {
        switch (classify_word(word))
        {
            case WordCategory::Vowel:     ++vowels;     break;
            case WordCategory::Consonant: ++consonants; break;
            case WordCategory::Other:     ++others;     break;
        }
    }

    std::println("{} гласных, {} согласных, {} остальные символы.", vowels, consonants, others);
}
*/