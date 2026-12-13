#include "etl/virtual/machine.hpp"
#include "cformat/test.h"
#include <cstdint>
#include <stdexcept>

template <typename Machine>
bool verify_machine_state()
{
    Machine machine;

    machine.set_register("accumulator", 42);
    bool result = machine.has_register("accumulator");
    result &= machine.get_register("accumulator") == 42;
    result &= machine.remove_register("accumulator");
    result &= !machine.has_register("accumulator");

    machine.add_segment("memory", 2);
    result &= machine.has_segment("memory");
    result &= machine.get_segment_size("memory") == 2;
    result &= machine.read_byte("memory", 0) == 0;

    machine.write_byte("memory", 0, 0x2a);
    result &= machine.read_byte("memory", 0) == 0x2a;
    result &= machine.read_byte("memory") == 0x2a;
    result &= machine.advance_segment_index("memory");
    machine.write_byte("memory", 0x7f);
    result &= machine.read_byte("memory", 1) == 0x7f;
    result &= !machine.advance_segment_index("memory");

    result &= machine.remove_segment("memory");
    result &= !machine.has_segment("memory");
    return result;
}

TEST_MAIN(etl_virtual_machine);

    TEST_ASSERT(verify_machine_state<etl::Virtual::machine_8>());
    TEST_ASSERT(verify_machine_state<etl::Virtual::machine_16>());
    TEST_ASSERT(verify_machine_state<etl::Virtual::machine_32>());
    TEST_ASSERT(verify_machine_state<etl::Virtual::machine_64>());

    etl::Virtual::machine_8 machine;
    bool missing_register_rejected = false;
    try
    {
        machine.get_register("missing");
    }
    catch (const std::out_of_range &)
    {
        missing_register_rejected = true;
    }
    TEST_ASSERT(missing_register_rejected);

    machine.add_segment("small", 1);
    bool duplicate_segment_rejected = false;
    try
    {
        machine.add_segment("small", 1);
    }
    catch (const std::invalid_argument &)
    {
        duplicate_segment_rejected = true;
    }
    TEST_ASSERT(duplicate_segment_rejected);

    bool invalid_index_rejected = false;
    try
    {
        machine.set_segment_index("small", 1);
    }
    catch (const std::out_of_range &)
    {
        invalid_index_rejected = true;
    }
    TEST_ASSERT(invalid_index_rejected);

TEST_EXIT(true)
