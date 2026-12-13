#include "etl/warning.hpp"
#include "cformat/test.h"

TEST_MAIN(etl_warning);

    etl::warning default_warning;
    TEST_ASSERT(default_warning.get_name() == "Undefined");
    TEST_ASSERT(default_warning.get_des() == "This warning has no description");
    TEST_ASSERT(!default_warning.none());

    etl::warning warning("Deprecated", "Use the replacement API");
    TEST_ASSERT(warning.get_name() == "Deprecated");
    TEST_ASSERT(warning.get_des() == "Use the replacement API");
    TEST_ASSERT(warning.get() == "Warning[Deprecated]: Use the replacement API.\n");
    warning.replace("Updated", "New description");
    TEST_ASSERT(warning.get_name() == "Updated");
    TEST_ASSERT(warning.get_des() == "New description");

    warning = std::string("Assigned");
    TEST_ASSERT(warning.get_name() == "Assigned");
    TEST_ASSERT(warning.get_des().empty());

TEST_EXIT(true)