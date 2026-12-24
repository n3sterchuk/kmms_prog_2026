set(SORTS
    bubble_sort_classic
    bubble_sort_no_swaped_opt
    bubble_sort_right_border_opt
    shaker_sort
    shaker_sort_right_border_opt
    odd_even_sort
    comb_sort
    selection_sort
    insertion_sort
    insertion_sort_binary
    shell_sort
    quick_sort
    merge_sort
    heap_sort
    intro_sort
    msd_sort
    lsd_sort
)

foreach(SORT_NAME IN LISTS SORTS)
    set(TEST_NAME test_${SORT_NAME})
    add_executable(${TEST_NAME} ${TEST_NAME}.cpp)
    target_link_libraries(${TEST_NAME} gtest ${SORT_LIB})
    add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})
endforeach()
