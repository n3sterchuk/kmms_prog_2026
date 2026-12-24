set(SOURCES sort.cpp sort.hpp)
add_library(${SORT_LIB} SHARED ${SOURCES})
target_include_directories(${SORT_LIB} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Экспорт функций из DLL на Windows.
set_target_properties(${SORT_LIB} PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
