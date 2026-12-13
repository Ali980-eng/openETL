#include "etl/exception.hpp"
#include "cformat/test.h"

TEST_MAIN(etl_exception);

    const etl::exception base("base message");
    TEST_ASSERT(std::string(base.what()) == "base message");
    TEST_ASSERT(base.get_message() == "base message");

    const etl::OutOfRange range_error("out of range", 5, 3);
    TEST_ASSERT(range_error.get_message() == "out of range");
    TEST_ASSERT(range_error.get_index() == 5);
    TEST_ASSERT(range_error.get_valid_size() == 3);

    const etl::wrong_indexing index_error = etl::Exception::invalid_index(-4);
    TEST_ASSERT(index_error.get_invalid_index() == -4);
    TEST_ASSERT(index_error.get_message() == "Invalid index: -4");

    const etl::wrong_input input_error("bad input", "abc");
    TEST_ASSERT(input_error.get_input_value() == "abc");

TEST_EXIT(true)