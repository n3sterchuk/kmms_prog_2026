#include "sort.hpp"
#include <cstdint>

static void swap_elements(int& first, int& second) {
    int temp = first;
    first = second;
    second = temp;
}

void biv::bubble_sort_classic(int* const arr, const int size) {
    for (int i = 0; i < size - 1; ++i) {
        for (int j = 0; j < size - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void biv::bubble_sort_no_swaped_opt(int* const arr, const int size) {
    for (int i = 0; i < size - 1; ++i) {
        bool changed = false;
        for (int j = 0; j < size - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                swap_elements(arr[j], arr[j + 1]);
                changed = true;
            }
        }
        if (!changed) {
            break;
        }
    }
}

void biv::bubble_sort_right_border_opt(int* const arr, const int size) {
    int right = size - 1;

    while (right > 0) {
        int last = 0;
        for (int i = 0; i < right; ++i) {
            if (arr[i] > arr[i + 1]) {
                swap_elements(arr[i], arr[i + 1]);
                last = i;
            }
        }
        right = last;
    }
}

static void shaker(int* const arr, const int size, const bool use_last) {
    int left = 0;
    int right = size - 1;

    while (left < right) {
        int last = left;
        for (int i = left; i < right; ++i) {
            if (arr[i] > arr[i + 1]) {
                swap_elements(arr[i], arr[i + 1]);
                last = i;
            }
        }

        if (use_last) {
            right = last;
        } else {
            --right;
        }

        bool changed = false;
        for (int i = right; i > left; --i) {
            if (arr[i - 1] > arr[i]) {
                swap_elements(arr[i - 1], arr[i]);
                changed = true;
            }
        }
        if (!changed) {
            break;
        }
        ++left;
    }
}

void biv::shaker_sort(int* const arr, const int size) {
    shaker(arr, size, false);
}

void biv::shaker_sort_right_border_opt(int* const arr, const int size) {
    shaker(arr, size, true);
}

void biv::odd_even_sort(int* const arr, const int size) {
    bool changed = true;
    while (changed) {
        changed = false;
        for (int start = 0; start < 2; ++start) {
            for (int i = start; i < size - 1; i += 2) {
                if (arr[i] > arr[i + 1]) {
                    swap_elements(arr[i], arr[i + 1]);
                    changed = true;
                }
            }
        }
    }
}

void biv::comb_sort(int* const arr, const int size) {
    int step = size;
    bool changed = true;

    while (step > 1 || changed) {
        step = int(step / 1.3);
        if (step < 1) {
            step = 1;
        }

        changed = false;
        for (int i = step; i < size; ++i) {
            if (arr[i - step] > arr[i]) {
                swap_elements(arr[i - step], arr[i]);
                changed = true;
            }
        }
    }
}

void biv::selection_sort(int* const arr, const int size) {
    for (int i = 0; i < size - 1; ++i) {
        int min_index = i;
        for (int j = i + 1; j < size; ++j) {
            if (arr[j] < arr[min_index]) {
                min_index = j;
            }
        }
        swap_elements(arr[i], arr[min_index]);
    }
}

void biv::insertion_sort(int* const arr, const int size) {
    for (int i = 1; i < size; ++i) {
        int temp = arr[i];
        int j = i;

        while (j > 0 && arr[j - 1] > temp) {
            arr[j] = arr[j - 1];
            --j;
        }
        arr[j] = temp;
    }
}

void biv::insertion_sort_binary(int* const arr, const int size) {
    for (int i = 1; i < size; ++i) {
        int temp = arr[i];
        int left = 0;
        int right = i;

        while (left < right) {
            int middle = left + (right - left) / 2;
            if (arr[middle] <= temp) {
                left = middle + 1;
            } else {
                right = middle;
            }
        }

        for (int j = i; j > left; --j) {
            arr[j] = arr[j - 1];
        }
        arr[left] = temp;
    }
}

void biv::shell_sort(int* const arr, const int size) {
    for (int step = size / 2; step > 0; step /= 2) {
        for (int i = step; i < size; ++i) {
            int temp = arr[i];
            int j = i;
            while (j >= step && arr[j - step] > temp) {
                arr[j] = arr[j - step];
                j -= step;
            }
            arr[j] = temp;
        }
    }
}

static void sift_down(int* const arr, const int size, int root) {
    while (root < size / 2) {
        int child = 2 * root + 1;
        if (child + 1 < size && arr[child + 1] > arr[child]) {
            ++child;
        }
        if (arr[root] >= arr[child]) {
            break;
        }
        swap_elements(arr[root], arr[child]);
        root = child;
    }
}

void biv::heap_sort(int* const arr, const int size) {
    for (int i = size / 2 - 1; i >= 0; --i) {
        sift_down(arr, size, i);
    }
    for (int i = size - 1; i > 0; --i) {
        swap_elements(arr[0], arr[i]);
        sift_down(arr, i, 0);
    }
}

static int median(int first, int middle, int last) {
    if (first > middle) {
        swap_elements(first, middle);
    }
    if (middle > last) {
        swap_elements(middle, last);
    }
    if (first > middle) {
        return first;
    }
    return middle;
}

static void partition_sort(int* arr, int size, int depth) {
    while (size > 1) {
        if (depth >= 0) {
            if (size <= 16) {
                biv::insertion_sort(arr, size);
                return;
            }
            if (depth == 0) {
                biv::heap_sort(arr, size);
                return;
            }
            --depth;
        }

        const int pivot = median(arr[0], arr[size / 2], arr[size - 1]);
        int left = 0;
        int right = size - 1;
        int i = 0;

        while (i <= right) {
            if (arr[i] < pivot) {
                swap_elements(arr[i], arr[left]);
                ++left;
                ++i;
            } else if (arr[i] > pivot) {
                swap_elements(arr[i], arr[right]);
                --right;
            } else {
                ++i;
            }
        }

        int right_size = size - right - 1;
        if (left < right_size) {
            partition_sort(arr, left, depth);
            arr += right + 1;
            size = right_size;
        } else {
            partition_sort(arr + right + 1, right_size, depth);
            size = left;
        }
    }
}

void biv::quick_sort(int* const arr, const int size) {
    partition_sort(arr, size, -1);
}

void biv::intro_sort(int* const arr, const int size) {
    int depth = 0;
    for (int i = size; i > 1; i /= 2) {
        depth += 2;
    }
    partition_sort(arr, size, depth);
}

static void merge(int* const arr, const int size, int* const temp) {
    if (size < 2) {
        return;
    }

    const int middle = size / 2;
    merge(arr, middle, temp);
    merge(arr + middle, size - middle, temp);

    int i = 0;
    int j = middle;
    for (int k = 0; k < size; ++k) {
        if (j == size || (i < middle && arr[i] <= arr[j])) {
            temp[k] = arr[i];
            ++i;
        } else {
            temp[k] = arr[j];
            ++j;
        }
    }
    for (int k = 0; k < size; ++k) {
        arr[k] = temp[k];
    }
}

void biv::merge_sort(int* const arr, const int size) {
    if (size < 2) {
        return;
    }
    int* temp = new int[size];
    merge(arr, size, temp);
    delete[] temp;
}

static int get_byte(const int number, const int shift) {
    static_assert(sizeof(int) == sizeof(std::uint32_t));
    const std::uint32_t key = std::uint32_t(number) ^ 0x80000000u;
    return (key >> shift) & 255;
}

static void distribute(int* const arr, const int size, int* const temp,
                       int* const count, const int shift) {
    for (int i = 0; i < size; ++i) {
        int digit = get_byte(arr[i], shift);
        ++count[digit];
    }

    int sum = 0;
    for (int i = 0; i < 256; ++i) {
        int amount = count[i];
        count[i] = sum;
        sum += amount;
    }

    for (int i = 0; i < size; ++i) {
        int digit = get_byte(arr[i], shift);
        temp[count[digit]] = arr[i];
        ++count[digit];
    }
    for (int i = 0; i < size; ++i) {
        arr[i] = temp[i];
    }
}

static void msd(int* const arr, const int size, int* const temp, const int shift) {
    int count[256] = {};
    distribute(arr, size, temp, count, shift);
    if (shift == 0) {
        return;
    }

    int left = 0;
    for (int i = 0; i < 256; ++i) {
        int part_size = count[i] - left;
        if (part_size > 1) {
            msd(arr + left, part_size, temp, shift - 8);
        }
        left = count[i];
    }
}

void biv::msd_sort(int* const arr, const int size) {
    if (size < 2) {
        return;
    }
    int* temp = new int[size];
    msd(arr, size, temp, 24);
    delete[] temp;
}

void biv::lsd_sort(int* const arr, const int size) {
    if (size < 2) {
        return;
    }
    int* temp = new int[size];
    for (int shift = 0; shift < 32; shift += 8) {
        int count[256] = {};
        distribute(arr, size, temp, count, shift);
    }
    delete[] temp;
}
