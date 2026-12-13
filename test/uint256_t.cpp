#include "etl/int/uint256_t.hpp"
#include "cformat/test.h"
#include <stdexcept>

namespace
{
    template <typename Exception, typename Function>
    bool expect_throw(Function &&function)
    {
        try
        {
            function();
        }
        catch (const Exception &)
        {
            return true;
        }
        return false;
    }
}

TEST_MAIN(etl_uint256_t);

    using etl::uint256_t;

    constexpr uint256_t zero;
    static_assert(zero == 0);

    const uint256_t maximum("115792089237316195423570985008687907853269984665640564039457584007913129639935");
    TEST_ASSERT(maximum == uint256_t::max());
    TEST_ASSERT(maximum.to_string() == "115792089237316195423570985008687907853269984665640564039457584007913129639935");
    TEST_ASSERT(uint256_t("340282366920938463463374607431768211456").to_string() ==
                "340282366920938463463374607431768211456");

    const uint256_t wide("340282366920938463463374607431768211456");
    TEST_ASSERT((wide * 3 / 2).to_string() == "510423550381407695195061911147652317184");
    TEST_ASSERT(uint256_t(17) / 5 == 3);
    TEST_ASSERT(uint256_t(17) % 5 == 2);
    TEST_ASSERT((uint256_t(1) << 200).to_string() ==
                "1606938044258990275541962092341162602522202993782792835301376");
    TEST_ASSERT((uint256_t(255) & 15) == 15);
    TEST_ASSERT((uint256_t(12) ^ 10) == 6);
    TEST_ASSERT(uint256_t(1234567890123456789ULL).get_long_long() == 1234567890123456789LL);
    TEST_ASSERT(uint256_t("123456789012345678901234567890").to_string() == "123456789012345678901234567890");

    TEST_ASSERT(expect_throw<std::overflow_error>([&] { (void)(maximum + 1); }));
    TEST_ASSERT(expect_throw<std::overflow_error>([&] { (void)(maximum * 2); }));
    TEST_ASSERT(expect_throw<std::overflow_error>([&] { (void)(uint256_t(1) << 256); }));
    TEST_ASSERT(expect_throw<std::underflow_error>([&] { (void)(uint256_t(0) - 1); }));
    TEST_ASSERT(expect_throw<std::underflow_error>([] { (void)uint256_t(-1); }));
    TEST_ASSERT(expect_throw<std::domain_error>([&] { (void)(uint256_t(1) / 0); }));
    TEST_ASSERT(expect_throw<std::invalid_argument>([] { (void)uint256_t("-1"); }));
    TEST_ASSERT(expect_throw<std::invalid_argument>([] { (void)uint256_t("12x"); }));

TEST_EXIT(true)
