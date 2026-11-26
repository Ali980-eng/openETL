#include "etl/control.hpp"
#include "cformat/test.h"
#include <stdexcept>

TEST_MAIN(etl_control);

    etl::p_controller proportional(2.0, 3.0, [](double time) { return time; });
    proportional.reserve_output_values(4);
    TEST_ASSERT(proportional.compute(1.0) == 4.0);
    TEST_ASSERT(proportional.get_output_values().at(1.0) == 4.0);

    etl::i_controller integral(1.0, 2.0, [](double) { return 0.0; });
    TEST_ASSERT(integral.compute(0.0) == 0.0);
    TEST_ASSERT(integral.compute(1.0) == 2.0);
    TEST_ASSERT(integral.compute(2.0) == 4.0);
    integral.clear_output_values();
    TEST_ASSERT(integral.get_output_values().empty());
    TEST_ASSERT(integral.compute(3.0) == 6.0);

    etl::d_controller derivative(1.0, 0.0, [](double time) { return time * time; });
    TEST_ASSERT(derivative.compute(0.0) == 0.0);
    TEST_ASSERT(derivative.compute(1.0) == -1.0);
    TEST_ASSERT(derivative.compute(3.0) == -4.0);

    bool rejected_duplicate_time = false;
    try
    {
        (void)integral.compute(2.0);
    }
    catch (const std::invalid_argument &)
    {
        rejected_duplicate_time = true;
    }
    TEST_ASSERT(rejected_duplicate_time);

    bool rejected_zero_step = false;
    try
    {
        proportional.compute_over_time(0.0, 1.0, 0.0);
    }
    catch (const std::invalid_argument &)
    {
        rejected_zero_step = true;
    }
    TEST_ASSERT(rejected_zero_step);

    bool rejected_missing_input = false;
    try
    {
        etl::p_controller().compute(0.0);
    }
    catch (const std::logic_error &)
    {
        rejected_missing_input = true;
    }
    TEST_ASSERT(rejected_missing_input);

    etl::block_controller block;
    block.proportional().set(1.0, 0.0, [](double) { return 0.0; });
    TEST_ASSERT(block.proportional().compute(0.0) == 0.0);

TEST_EXIT(true)
