#include "etl/stream.hpp"
#include "cformat/test.h"
#include <stdexcept>

TEST_MAIN(etl_stream);

    etl::vstream<int> values;
    TEST_ASSERT(values.empty());
    values << std::vector<int>{1, 2};
    values << std::vector<int>{3};
    TEST_ASSERT(values.size() == 2);

    std::vector<int> extracted;
    values >> extracted;
    TEST_ASSERT(extracted == std::vector<int>({1, 2}));
    values >> extracted;
    TEST_ASSERT(extracted == std::vector<int>({3}));
    TEST_ASSERT(values.empty());

    bool empty_stream_rejected = false;
    try
    {
        values >> extracted;
    }
    catch (const std::out_of_range &)
    {
        empty_stream_rejected = true;
    }
    TEST_ASSERT(empty_stream_rejected);

TEST_EXIT(true)