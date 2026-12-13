#include "etl/int/int256_t.hpp"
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

TEST_MAIN(etl_int256_t);

    using etl::int256_t;

    constexpr int256_t zero;
    constexpr int256_t negative_one(-1);
    static_assert(zero == 0);
    static_assert(negative_one < 0);

    const int256_t maximum("57896044618658097711785492504343953926634992332820282019728792003956564819967");
    const int256_t minimum("-57896044618658097711785492504343953926634992332820282019728792003956564819968");
    TEST_ASSERT(maximum == int256_t::max());
    TEST_ASSERT(minimum == int256_t::min());
    TEST_ASSERT(maximum.to_string() == "57896044618658097711785492504343953926634992332820282019728792003956564819967");
    TEST_ASSERT(minimum.to_string() == "-57896044618658097711785492504343953926634992332820282019728792003956564819968");

    const int256_t wide("340282366920938463463374607431768211456");
    TEST_ASSERT((wide * 3 / 2).to_string() == "510423550381407695195061911147652317184");
    TEST_ASSERT(int256_t(-17) / 5 == -3);
    TEST_ASSERT(int256_t(-17) % 5 == -2);
    TEST_ASSERT(int256_t(17) % -5 == 2);
    TEST_ASSERT(int256_t(-10) < -5);
    TEST_ASSERT(int256_t(-1) > -2);
    TEST_ASSERT(minimum < minimum + 1);
    TEST_ASSERT(maximum > maximum - 1);
    TEST_ASSERT(int256_t(-5) >> 1 == -3);
    TEST_ASSERT((int256_t(-3) << 1) == -6);
    TEST_ASSERT((int256_t(-1) & 255) == 255);
    TEST_ASSERT((int256_t(12) ^ 10) == 6);
    TEST_ASSERT(++int256_t(0) == 1);
    TEST_ASSERT(int256_t("123456789012345678901234567890").to_string() == "123456789012345678901234567890");

    TEST_ASSERT(expect_throw<std::overflow_error>([&] { (void)(maximum + 1); }));
    TEST_ASSERT(expect_throw<std::overflow_error>([&] { (void)(minimum - 1); }));
    TEST_ASSERT(expect_throw<std::overflow_error>([&] { (void)(minimum / -1); }));
    TEST_ASSERT(expect_throw<std::overflow_error>([&] { (void)(maximum * 2); }));
    TEST_ASSERT(expect_throw<std::overflow_error>([&] { (void)(-minimum); }));
    TEST_ASSERT(expect_throw<std::overflow_error>([&] { (void)(int256_t(1) << 255); }));
    TEST_ASSERT(expect_throw<std::domain_error>([&] { (void)(int256_t(1) / 0); }));
    TEST_ASSERT(expect_throw<std::invalid_argument>([] { (void)int256_t("12x"); }));

TEST_EXIT(true)
