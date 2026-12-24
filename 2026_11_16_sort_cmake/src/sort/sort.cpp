#include "sort.hpp"
#include <utility>

void biv::bubble_sort_classic(int* arr, const int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void biv::bubble_sort_no_swaped_opt(int* arr, const int size) {
    for (int i = 0; i < size - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < size - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void biv::bubble_sort_right_border_opt(int* arr, const int size) {
    int right = size - 1;
    while (right > 0) {
        int last_swap = 0;
        for (int i = 0; i < right; i++) {
            if (arr[i] > arr[i + 1]) {
                std::swap(arr[i], arr[i + 1]);
                last_swap = i;
            }
        }
        right = last_swap;
    }
}

void biv::shaker_sort(int* arr, const int size) {
    int left = 0;
    int right = size - 1;
    while (left < right) {
        for (int i = left; i < right; i++) {
            if (arr[i] > arr[i + 1]) {
                std::swap(arr[i], arr[i + 1]);
            }
        }
        right--;
        for (int i = right; i > left; i--) {
            if (arr[i - 1] > arr[i]) {
                std::swap(arr[i - 1], arr[i]);
            }
        }
        left++;
    }
}

void biv::shaker_sort_right_border_opt(int* arr, const int size) {
    int left = 0;
    int right = size - 1;
    while (left < right) {
        int last_swap = left;
        for (int i = left; i < right; i++) {
            if (arr[i] > arr[i + 1]) {
                std::swap(arr[i], arr[i + 1]);
                last_swap = i;
            }
        }
        right = last_swap;
        for (int i = right; i > left; i--) {
            if (arr[i - 1] > arr[i]) {
                std::swap(arr[i - 1], arr[i]);
            }
        }
        left++;
    }
}

void biv::odd_even_sort(int* arr, const int size) {
    bool sorted = false;
    while (!sorted) {
        sorted = true;
        for (int i = 1; i < size - 1; i += 2) {
            if (arr[i] > arr[i + 1]) {
                std::swap(arr[i], arr[i + 1]);
                sorted = false;
            }
        }
        for (int i = 0; i < size - 1; i += 2) {
            if (arr[i] > arr[i + 1]) {
                std::swap(arr[i], arr[i + 1]);
                sorted = false;
            }
        }
    }
}

void biv::comb_sort(int* arr, const int size) {
    if (size < 2) return;
    const double factor = 1.25;
    int step = size - 1;
    bool swapped = true;
    while (step > 1 || swapped) {
        swapped = false;
        for (int i = 0; i < size - step; i++) {
            if (arr[i] > arr[i + step]) {
                std::swap(arr[i], arr[i + step]);
                swapped = true;
            }
        }
        if (step > 1) {
            step /= factor;
            swapped = true;
        }
    }
}

void biv::selection_sort(int* arr, const int size) {
    for (int i = 0; i < size - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        std::swap(arr[i], arr[min_idx]);
    }
}

void biv::insertion_sort(int* arr, const int size) {
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void biv::insertion_sort_binary(int* arr, const int size) {
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int left = 0;
        int right = i;
        while (left < right) {
            int mid = left + (right - left) / 2;
            if (arr[mid] <= key) {
                left = mid + 1;
            } else {
                right = mid;
            }
        }
        for (int j = i; j > left; j--) {
            arr[j] = arr[j - 1];
        }
        arr[left] = key;
    }
}

void biv::shell_sort(int* arr, const int size) {
    int step = size / 2;
    while (step > 0) {
        for (int i = step; i < size; i++) {
            int j = i;
            int x = arr[j];
            while (j >= step && x < arr[j - step]) {
                arr[j] = arr[j - step];
                j -= step;
            }
            arr[j] = x;
        }
        step /= 2;
    }
}

// Разбиение массива с выбором опорного элемента как медианы трёх.
static void partition(int* arr, int beg, int end, int& i, int& j) {
    int mid = beg + (end - beg) / 2;
    if (arr[mid] < arr[beg]) std::swap(arr[mid], arr[beg]);
    if (arr[end] < arr[beg]) std::swap(arr[end], arr[beg]);
    if (arr[end] < arr[mid]) std::swap(arr[end], arr[mid]);
    int pivot = arr[mid];
    i = beg;
    j = end;
    while (i <= j) {
        while (arr[i] < pivot) i++;
        while (arr[j] > pivot) j--;
        if (i <= j) {
            std::swap(arr[i], arr[j]);
            i++;
            j--;
        }
    }
}

static void quick_sort_rec(int* arr, int beg, int end) {
    while (beg < end) {
        int i, j;
        partition(arr, beg, end, i, j);
        // Меньшую часть сортируем рекурсивно, большую — в цикле.
        if (j - beg < end - i) {
            quick_sort_rec(arr, beg, j);
            beg = i;
        } else {
            quick_sort_rec(arr, i, end);
            end = j;
        }
    }
}

void biv::quick_sort(int* arr, const int size) {
    quick_sort_rec(arr, 0, size - 1);
}

static void merge_sort_rec(int* arr, int* temp, int beg, int end) {
    if (beg >= end) return;
    int mid = beg + (end - beg) / 2;
    merge_sort_rec(arr, temp, beg, mid);
    merge_sort_rec(arr, temp, mid + 1, end);

    int i = beg;
    int j = mid + 1;
    int k = beg;
    while (i <= mid && j <= end) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }
    while (i <= mid) temp[k++] = arr[i++];
    while (j <= end) temp[k++] = arr[j++];
    for (int p = beg; p <= end; p++) {
        arr[p] = temp[p];
    }
}

void biv::merge_sort(int* arr, const int size) {
    if (size < 2) return;
    int* temp = new int[size];
    merge_sort_rec(arr, temp, 0, size - 1);
    delete[] temp;
}

static void heapify(int* arr, int size, int root) {
    while (root < size / 2) {
        int largest = root;
        int left = 2 * root + 1;
        int right = left + 1;
        if (arr[left] > arr[largest]) largest = left;
        if (right < size && arr[right] > arr[largest]) largest = right;
        if (largest == root) break;
        std::swap(arr[root], arr[largest]);
        root = largest;
    }
}

void biv::heap_sort(int* arr, const int size) {
    for (int i = size / 2 - 1; i >= 0; i--) {
        heapify(arr, size, i);
    }
    for (int i = size - 1; i > 0; i--) {
        std::swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

static void intro_sort_rec(int* arr, int beg, int end, int depth) {
    if (beg >= end) return;
    int size = end - beg + 1;
    if (size <= 16) {
        biv::insertion_sort(arr + beg, size);
        return;
    }
    if (depth == 0) {
        biv::heap_sort(arr + beg, size);
        return;
    }
    int i, j;
    partition(arr, beg, end, i, j);
    intro_sort_rec(arr, beg, j, depth - 1);
    intro_sort_rec(arr, i, end, depth - 1);
}

void biv::intro_sort(int* arr, const int size) {
    int depth = 0;
    for (int n = size; n > 1; n /= 2) {
        depth += 2;
    }
    intro_sort_rec(arr, 0, size - 1, depth);
}

// Сдвиг относительно минимума позволяет сортировать и отрицательные числа.
static int digit(int value, int min_value, long long place) {
    long long key = static_cast<long long>(value) - min_value;
    return (key / place) % 10;
}

static void find_min_max(int* arr, int size, int& min_value, int& max_value) {
    min_value = arr[0];
    max_value = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] < min_value) min_value = arr[i];
        if (arr[i] > max_value) max_value = arr[i];
    }
}

// Устойчивое распределение по одному десятичному разряду.
static void distribute(int* arr, int* temp, int size, int min_value,
                       long long place, int* count) {
    for (int i = 0; i < size; i++) {
        count[digit(arr[i], min_value, place)]++;
    }
    int pos[10];
    pos[0] = 0;
    for (int i = 1; i < 10; i++) {
        pos[i] = pos[i - 1] + count[i - 1];
    }
    for (int i = 0; i < size; i++) {
        int d = digit(arr[i], min_value, place);
        temp[pos[d]++] = arr[i];
    }
    for (int i = 0; i < size; i++) {
        arr[i] = temp[i];
    }
}

static void msd_sort_rec(int* arr, int* temp, int size, int min_value,
                         long long place) {
    if (size < 2 || place == 0) return;
    int count[10] = {};
    distribute(arr, temp, size, min_value, place, count);
    int start = 0;
    for (int i = 0; i < 10; i++) {
        if (count[i] > 1) {
            msd_sort_rec(arr + start, temp, count[i], min_value, place / 10);
        }
        start += count[i];
    }
}

void biv::msd_sort(int* arr, const int size) {
    if (size < 2) return;
    int min_value, max_value;
    find_min_max(arr, size, min_value, max_value);
    long long range = static_cast<long long>(max_value) - min_value;
    long long place = 1;
    while (range / place >= 10) place *= 10;
    int* temp = new int[size];
    msd_sort_rec(arr, temp, size, min_value, place);
    delete[] temp;
}

void biv::lsd_sort(int* arr, const int size) {
    if (size < 2) return;
    int min_value, max_value;
    find_min_max(arr, size, min_value, max_value);
    long long range = static_cast<long long>(max_value) - min_value;
    int* temp = new int[size];
    for (long long place = 1; range / place > 0; place *= 10) {
        int count[10] = {};
        distribute(arr, temp, size, min_value, place, count);
    }
    delete[] temp;
}
