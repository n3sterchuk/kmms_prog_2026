#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

#include "sort.hpp"

struct Sorting {
    const char* name;
    void (*sort)(int*, const int);
};

int main() {
    Sorting sorts[] = {
        {"bubble_sort_classic", biv::bubble_sort_classic},
        {"bubble_sort_no_swaped_opt", biv::bubble_sort_no_swaped_opt},
        {"bubble_sort_right_border_opt", biv::bubble_sort_right_border_opt},
        {"shaker_sort", biv::shaker_sort},
        {"shaker_sort_right_border_opt", biv::shaker_sort_right_border_opt},
        {"odd_even_sort", biv::odd_even_sort},
        {"comb_sort", biv::comb_sort},
        {"selection_sort", biv::selection_sort},
        {"insertion_sort", biv::insertion_sort},
        {"insertion_sort_binary", biv::insertion_sort_binary},
        {"shell_sort", biv::shell_sort},
        {"quick_sort", biv::quick_sort},
        {"merge_sort", biv::merge_sort},
        {"heap_sort", biv::heap_sort},
        {"intro_sort", biv::intro_sort},
        {"msd_sort", biv::msd_sort},
        {"lsd_sort", biv::lsd_sort}
    };
    const int sorts_count = sizeof(sorts) / sizeof(sorts[0]);
    const int sizes[] = {10000, 100000};
    double times[sorts_count][2];

    std::mt19937 generator(42);
    std::uniform_int_distribution<int> distribution(-1000000, 1000000);

    for (int s = 0; s < 2; s++) {
        const int size = sizes[s];
        std::vector<int> original(size);
        for (int i = 0; i < size; i++) {
            original[i] = distribution(generator);
        }
        // Эталон нужен только для проверки результата после замера.
        std::vector<int> expected = original;
        std::sort(expected.begin(), expected.end());

        for (int i = 0; i < sorts_count; i++) {
            std::vector<int> copy = original;
            auto start = std::chrono::steady_clock::now();
            sorts[i].sort(copy.data(), size);
            auto end = std::chrono::steady_clock::now();
            times[i][s] = std::chrono::duration<double, std::milli>(end - start).count();
            if (copy != expected) {
                std::cerr << "Ошибка сортировки: " << sorts[i].name << '\n';
                return 1;
            }
        }
    }

    std::cout << "# Результаты замеров сортировок\n\n";
    std::cout << "Массивы случайных целых чисел от -1000000 до 1000000. "
                 "Seed = 42. Каждая сортировка получает копию одного и того же "
                 "массива данного размера. Время указано в миллисекундах, "
                 "без копирования и проверки результата. Один замер на сортировку.\n\n";
    std::cout << "| Сортировка | 10 000, мс | 100 000, мс |\n";
    std::cout << "| --- | ---: | ---: |\n";
    std::cout << std::fixed << std::setprecision(3);
    for (int i = 0; i < sorts_count; i++) {
        std::cout << "| " << sorts[i].name << " | " << times[i][0]
                  << " | " << times[i][1] << " |\n";
    }
}
