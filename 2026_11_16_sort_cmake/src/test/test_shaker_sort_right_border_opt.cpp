#include <gtest/gtest.h>
#include <climits>

#include "sort.hpp"

TEST(Equal, without_equal_elements) {
    int actual[] = {1, 8, 2, 5, 3, 11};
    const int actual_size = sizeof(actual) / sizeof(actual[0]);
    int expected[] = {1, 2, 3, 5, 8, 11};

    biv::shaker_sort_right_border_opt(actual, actual_size);

    for (int i = 0; i < actual_size; i++) {
        ASSERT_EQ(expected[i], actual[i]) << "Индекс: " << i;
    }
}

TEST(Equal, with_equal_and_negative_elements) {
    int actual[] = {5, -2, 5, 0, INT_MAX, -2, INT_MIN, 0};
    const int actual_size = sizeof(actual) / sizeof(actual[0]);
    int expected[] = {INT_MIN, -2, -2, 0, 0, 5, 5, INT_MAX};

    biv::shaker_sort_right_border_opt(actual, actual_size);

    for (int i = 0; i < actual_size; i++) {
        ASSERT_EQ(expected[i], actual[i]) << "Индекс: " << i;
    }
}

TEST(Equal, reversed_array) {
    const int actual_size = 24;
    int actual[actual_size];
    int expected[actual_size];
    for (int i = 0; i < actual_size; i++) {
        actual[i] = actual_size - i;
        expected[i] = i + 1;
    }

    biv::shaker_sort_right_border_opt(actual, actual_size);

    for (int i = 0; i < actual_size; i++) {
        ASSERT_EQ(expected[i], actual[i]) << "Индекс: " << i;
    }
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
