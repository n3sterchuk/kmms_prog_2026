# Результаты замеров сортировок

MacBook с Apple M3 (arm64), macOS 27.2, Apple Clang 21.0.0, сборка Release.

Массивы случайных целых чисел от -1000000 до 1000000. Seed = 42. Каждая сортировка получает копию одного и того же массива данного размера. Время указано в миллисекундах, без копирования и проверки результата. Один замер на сортировку.

| Сортировка | 10 000, мс | 100 000, мс |
| --- | ---: | ---: |
| bubble_sort_classic | 42.369 | 3919.108 |
| bubble_sort_no_swaped_opt | 28.384 | 3797.840 |
| bubble_sort_right_border_opt | 25.292 | 3769.385 |
| shaker_sort | 26.080 | 4437.855 |
| shaker_sort_right_border_opt | 27.160 | 4481.929 |
| odd_even_sort | 23.758 | 3024.810 |
| comb_sort | 0.411 | 5.274 |
| selection_sort | 48.538 | 4534.603 |
| insertion_sort | 6.986 | 721.765 |
| insertion_sort_binary | 1.801 | 196.227 |
| shell_sort | 0.559 | 7.722 |
| quick_sort | 0.410 | 4.896 |
| merge_sort | 0.405 | 4.752 |
| heap_sort | 0.194 | 2.731 |
| intro_sort | 0.355 | 4.529 |
| msd_sort | 0.341 | 1.378 |
| lsd_sort | 0.053 | 0.543 |
