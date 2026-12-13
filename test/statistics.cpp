#include "etl/statistics.hpp"
#include "cformat/test.h"

#include <limits>
#include <stdexcept>

TEST_MAIN(etl_statistics);

    etl::StatisticsContainer<> statistics;
    TEST_ASSERT(statistics.empty());
    TEST_ASSERT(statistics.size() == 0);

    statistics.insert("requests");
    statistics.insert("requests", 2.5);
    statistics.insert("errors", 2.0);
    TEST_ASSERT(statistics.find("requests"));
    TEST_ASSERT(statistics.get_value("requests") == 3.5);
    TEST_ASSERT(statistics.total_weight() == 5.5);
    TEST_ASSERT(statistics.size() == 2);

    statistics.set_weight("requests", 4.0);
    TEST_ASSERT(statistics.get_value("requests") == 4.0);
    TEST_ASSERT(statistics.erase("requests"));
    TEST_ASSERT(!statistics.erase("requests"));

    etl::StatisticsContainer<int> integer_statistics;
    integer_statistics.insert("count", std::numeric_limits<int>::max());
    bool overflow_rejected = false;
    try
    {
        integer_statistics.insert("count");
    }
    catch (const std::overflow_error &)
    {
        overflow_rejected = true;
    }
    TEST_ASSERT(overflow_rejected);
    TEST_ASSERT(integer_statistics.get_value("count") == std::numeric_limits<int>::max());

    etl::KeyValuePair<double> pair("latency", 12.5);
    TEST_ASSERT(pair.get_key() == "latency");
    TEST_ASSERT(pair.get_value() == 12.5);
    pair.setWeight(15.0);
    TEST_ASSERT(pair.get_value() == 15.0);

    statistics.clear();
    TEST_ASSERT(statistics.empty());
    TEST_ASSERT(statistics.total_weight() == 0.0);

TEST_EXIT(true)
