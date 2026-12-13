#include "etl/error.hpp"
#include "cformat/test.h"

TEST_MAIN(etl_error);

    etl::error default_error;
    TEST_ASSERT(!default_error.empty(true));
    TEST_ASSERT(!default_error.empty(false));
    TEST_ASSERT(default_error.length(true) > 0);

    etl::error custom_error("Invalid input", "The value is not valid");
    TEST_ASSERT(!custom_error.empty(true));
    TEST_ASSERT(!custom_error.empty(false));
    TEST_ASSERT(custom_error.length(true) == 13);
    TEST_ASSERT(custom_error.length(false) == 22);
    TEST_ASSERT(custom_error.get_line() > 0);
    TEST_ASSERT(custom_error.get_file().size() > 0);
    TEST_ASSERT(custom_error.printingFormat().find("Invalid input") != std::string::npos);

    etl::error factory_error = etl::err::bad_input("missing value");
    TEST_ASSERT(factory_error.printingFormat().find("missing value") != std::string::npos);

TEST_EXIT(true)