# Результаты замеров сортировок

MacBook с Apple M3 (arm64), macOS 27.2, Apple Clang 21.0.0, сборка Release.

Массивы случайных целых чисел от -1000000 до 1000000. Seed = 42. Каждая сортировка получает копию одного и того же массива данного размера. Время указано в миллисекундах, без копирования и проверки результата. Один замер на сортировку.

| Сортировка | 10 000, мс | 100 000, мс |
| --- | ---: | ---: |
| bubble_sort_classic | 35.631 | 3955.349 |
| bubble_sort_no_swaped_opt | 26.962 | 4104.001 |
| bubble_sort_right_border_opt | 24.782 | 4103.368 |
| shaker_sort | 31.848 | 4877.871 |
| shaker_sort_right_border_opt | 25.702 | 4693.766 |
| odd_even_sort | 24.177 | 3184.045 |
| comb_sort | 0.371 | 5.032 |
| selection_sort | 48.427 | 4613.607 |
| insertion_sort | 6.237 | 670.422 |
| insertion_sort_binary | 1.967 | 201.158 |
| shell_sort | 0.603 | 8.094 |
| quick_sort | 0.358 | 4.540 |
| merge_sort | 0.708 | 3.933 |
| heap_sort | 0.328 | 4.869 |
| intro_sort | 0.293 | 3.952 |
| msd_sort | 0.204 | 2.244 |
| lsd_sort | 0.116 | 1.269 |
