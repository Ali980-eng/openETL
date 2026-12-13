#include "cformat/test.h"
#include <vector>
#include "etl/function.hpp"

TEST_MAIN(etl_vector_functions);

    const std::vector<int> values = {10, 9, 39, 23};
    TEST_ASSERT(etl::reverse(values) == std::vector<int>({23, 39, 9, 10}));

    const std::vector<std::vector<int>> matrix = {
        {10, 29, 38},
        {29, 38},
        {2, 39, 39},
        {1}};
    TEST_ASSERT(etl::reverse(matrix) ==
                std::vector<std::vector<int>>({{1}, {39, 39, 2}, {38, 29}, {38, 29, 10}}));

    const std::vector<std::vector<int>> rectangular = {
        {77, 29, 39, 38, 29},
        {55, 32, 19, 20, 22},
        {33, 44, 90, 92, 35},
        {12, 11, 39, 38, 29}};
    TEST_ASSERT(etl::erase_row<int>(rectangular, 2) ==
                std::vector<std::vector<int>>({
                    {77, 29, 39, 38, 29},
                    {55, 32, 19, 20, 22},
                    {12, 11, 39, 38, 29}}));
    TEST_ASSERT(etl::erase_column<int>(rectangular, 2) ==
                std::vector<std::vector<int>>({
                    {77, 29, 38, 29},
                    {55, 32, 20, 22},
                    {33, 44, 92, 35},
                    {12, 11, 38, 29}}));
    TEST_ASSERT(etl::erase_row_column<int>(rectangular, 2, 2) ==
                std::vector<std::vector<int>>({
                    {77, 29, 38, 29},
                    {55, 32, 20, 22},
                    {12, 11, 38, 29}}));

TEST_EXIT(true)
