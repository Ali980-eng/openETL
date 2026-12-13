#include "cformat/test.h"
#include <string>
#include <vector>
#include "etl/function.hpp"

namespace
{
    bool is_m(char value)
    {
        return value == 'm';
    }
}

TEST_MAIN(etl_string_functions);

    TEST_ASSERT(etl::capitalize("string") == "String");
    TEST_ASSERT(etl::last_index("capitalize") == 9);
    TEST_ASSERT(etl::last_element("capitalize") == 'e');
    TEST_ASSERT(etl::remove("unit test", 4) == "unittest");
    TEST_ASSERT(etl::remove("mind", 'i') == "mnd");
    TEST_ASSERT(etl::remove("remove", is_m) == "reove");
    TEST_ASSERT(etl::sub_str("History", 2, 5) == "stor");
    TEST_ASSERT(etl::remove("Sam Altman", "Altman") == "Sam ");
    TEST_ASSERT(etl::reverse("function") == "noitcnuf");
    TEST_ASSERT(etl::insert("reerse", 'v', 2) == "reverse");
    TEST_ASSERT(etl::swap("today", 1, 3) == "tadoy");
    TEST_ASSERT(etl::replace("Success", 's', '*') == "Succe**");
    TEST_ASSERT(etl::convert("EDcIlPuB", true) == "edcilpub");
    TEST_ASSERT(etl::convert("EDcIlPuB", false) == "EDCILPUB");
    TEST_ASSERT(etl::standard_word("eDcIlPuB") == "Edcilpub");
    TEST_ASSERT(etl::standard_form("uNiT teSt") == "Unit Test");
    int char_sum = 0;
    for (char value : std::string("Unit Test"))
        char_sum += static_cast<int>(value);
    TEST_ASSERT(etl::sum_chars("Unit Test") == char_sum);
    TEST_ASSERT(etl::mult_chars("Unit Test") == [] {
        long long result = 1;
        for (char value : std::string("Unit Test"))
            result *= static_cast<long long>(value);
        return result;
    }());
    TEST_ASSERT(etl::split("Unit Test") == std::vector<std::string>({"Unit", "Test"}));

    int ascii_sum = 0;
    for (char value = ' '; value <= '~'; ++value)
        ascii_sum += static_cast<int>(value);
    TEST_ASSERT(etl::ascii_sum() == ascii_sum);

TEST_EXIT(true)
