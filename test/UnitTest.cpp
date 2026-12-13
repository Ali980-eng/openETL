#include "etl/test.hpp"
#include "cformat/test.h"

TEST_MAIN(etl_UnitTest);

    etl::TEST result("name", "description", true);
    TEST_ASSERT(result.get());
    TEST_ASSERT(result.get(true) == "name");
    TEST_ASSERT(result.get(false) == "description");

    result.set(false);
    TEST_ASSERT(!result.get());
    result.set(true);
    TEST_ASSERT(result.get());

TEST_EXIT(true)