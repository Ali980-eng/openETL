#include <string>
#include <vector>
#include "etl/function.hpp"
#include "cformat/test.h"

TEST_MAIN(etl_function);

    const std::vector<int> values = {10, 9, 39, 23};
    TEST_ASSERT(etl::reverse(values) == std::vector<int>({23, 39, 9, 10}));
    TEST_ASSERT(etl::isEqual(etl::reverse(values), std::vector<int>({23, 39, 9, 10})));
    TEST_ASSERT(etl::end(values) == 3);
    TEST_ASSERT(etl::end(std::vector<int>{}) == 0);
    TEST_ASSERT(!etl::isEqual(values, std::vector<int>({10, 9, 39})));

    const std::vector<int> extended = {23, 39, 9, 10, 100, 88, 66};
    TEST_ASSERT(etl::sub(extended, 2, 4) == std::vector<int>({9, 10, 100}));

    const std::vector<std::vector<int>> matrix = {
        {77, 29, 39},
        {55, 32, 19},
        {33, 44, 90},
        {12, 11, 38}};
    TEST_ASSERT(etl::erase_row<int>(matrix, 2) ==
                std::vector<std::vector<int>>({{77, 29, 39}, {55, 32, 19}, {12, 11, 38}}));
    TEST_ASSERT(etl::erase_column<int>(matrix, 1) ==
                std::vector<std::vector<int>>({{77, 39}, {55, 19}, {33, 90}, {12, 38}}));
    TEST_ASSERT(etl::erase_row_column<int>(matrix, 2, 1) ==
                std::vector<std::vector<int>>({{77, 39}, {55, 19}, {12, 38}}));

TEST_EXIT(true)
