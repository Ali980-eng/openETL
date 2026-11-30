#include "etl/int/int256_t.hpp"

#include <cassert>
#include <stdexcept>

namespace
{
    template <typename Exception, typename Function>
    void expect_throw(Function &&function)
    {
        bool thrown = false;
        try
        {
            function();
        }
        catch (const Exception &)
        {
            thrown = true;
        }
        assert(thrown);
    }
}

int main()
{
    using etl::int256_t;

    constexpr int256_t zero;
    constexpr int256_t negative_one(-1);
    static_assert(zero == 0);
    static_assert(negative_one < 0);

    const int256_t maximum("57896044618658097711785492504343953926634992332820282019728792003956564819967");
    const int256_t minimum("-57896044618658097711785492504343953926634992332820282019728792003956564819968");
    assert(maximum == int256_t::max());
    assert(minimum == int256_t::min());
    assert(maximum.to_string() == "57896044618658097711785492504343953926634992332820282019728792003956564819967");
    assert(minimum.to_string() == "-57896044618658097711785492504343953926634992332820282019728792003956564819968");

    const int256_t wide("340282366920938463463374607431768211456");
    assert((wide * 3 / 2).to_string() == "510423550381407695195061911147652317184");
    assert(int256_t(-17) / 5 == -3);
    assert(int256_t(-17) % 5 == -2);
    assert(int256_t(17) % -5 == 2);
    assert(int256_t(-10) < -5);
    assert(int256_t(-1) > -2);
    assert(minimum < minimum + 1);
    assert(maximum > maximum - 1);
    assert(int256_t(-5) >> 1 == -3);
    assert((int256_t(-3) << 1) == -6);
    assert((int256_t(-1) & 255) == 255);
    assert((int256_t(12) ^ 10) == 6);
    assert(++int256_t(0) == 1);
    assert(int256_t("123456789012345678901234567890").to_string() == "123456789012345678901234567890");

    expect_throw<std::overflow_error>([&] { (void)(maximum + 1); });
    expect_throw<std::overflow_error>([&] { (void)(minimum - 1); });
    expect_throw<std::overflow_error>([&] { (void)(minimum / -1); });
    expect_throw<std::overflow_error>([&] { (void)(maximum * 2); });
    expect_throw<std::overflow_error>([&] { (void)(-minimum); });
    expect_throw<std::overflow_error>([&] { (void)(int256_t(1) << 255); });
    expect_throw<std::domain_error>([&] { (void)(int256_t(1) / 0); });
    expect_throw<std::invalid_argument>([] { (void)int256_t("12x"); });
}
