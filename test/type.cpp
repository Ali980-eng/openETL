#include <string>
#include "cformat/types.h"
#include "cformat/test.h"
#include "etl/types.hpp"

TEST_MAIN(etl_type);

    TEST_ASSERT(etl::type<bool>() == "bool");
    TEST_ASSERT(etl::type<char>() == "char");
    TEST_ASSERT(etl::type<short>() == "short");
    TEST_ASSERT(etl::type<int>() == "int");
    TEST_ASSERT(etl::type<long>() == "long");
    TEST_ASSERT(etl::type<float>() == "float");
    TEST_ASSERT(etl::type<double>() == "double");
    TEST_ASSERT(etl::type<long double>() == "long double");
    TEST_ASSERT(etl::type<std::string>() == "str");

    TEST_ASSERT(etl::is_bool<bool>());
    TEST_ASSERT(!etl::is_bool<char>());
    TEST_ASSERT(etl::is_char<char>());
    TEST_ASSERT(!etl::is_char<short>());
    TEST_ASSERT(etl::is_short<short>());
    TEST_ASSERT(!etl::is_short<int>());
    TEST_ASSERT(etl::is_int<int>());
    TEST_ASSERT(!etl::is_int<long>());
    TEST_ASSERT(etl::is_float<float>());
    TEST_ASSERT(!etl::is_float<long>());
    TEST_ASSERT(etl::is_double<double>());
    TEST_ASSERT(!etl::is_double<bool>());
    TEST_ASSERT(etl::is_numeric<short>());
    TEST_ASSERT(!etl::is_numeric<bool>());
    TEST_ASSERT(etl::is_string<std::string>());
    TEST_ASSERT(!etl::is_string<int>());

TEST_EXIT(true)