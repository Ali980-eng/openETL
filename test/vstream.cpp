#include "etl/stream.hpp"
#include "cformat/test.h"
#include <stdexcept>

TEST_MAIN(etl_string_stream);

    etl::sstream stream("::");
    stream << "first::second::third";

    std::string value;
    stream >> value;
    TEST_ASSERT(value == "first");
    stream >> value;
    TEST_ASSERT(value == "second");
    stream >> value;
    TEST_ASSERT(value == "third");

    bool empty_stream_rejected = false;
    try
    {
        stream >> value;
    }
    catch (const std::out_of_range &)
    {
        empty_stream_rejected = true;
    }
    TEST_ASSERT(empty_stream_rejected);

TEST_EXIT(true)