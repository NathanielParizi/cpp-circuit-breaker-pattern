#include "pattern.hpp"
#include <cassert>

int main() {
    using namespace example;
    std::int64_t now = 0;
    Breaker breaker(2, 5, [&] { return now; });
    auto fail = []() -> int { throw std::runtime_error("Down"); };
    for (int i = 0; i < 2; ++i) {
        try { breaker.call(fail); assert(false); } catch (const CircuitOpen&) { assert(false); }
        catch (const std::runtime_error&) {}
    }
    int calls = 0;
    try { breaker.call([&] { return ++calls; }); assert(false); } catch (const CircuitOpen&) {}
    assert(calls == 0);
    now = 5;
    try { breaker.call(fail); assert(false); } catch (const CircuitOpen&) { assert(false); }
    catch (const std::runtime_error&) {}
    now = 9;
    try { breaker.call([&] { return ++calls; }); assert(false); } catch (const CircuitOpen&) {}
    now = 10;
    assert(breaker.call([&] { return ++calls; }) == 1);
    assert(breaker.call([&] { return ++calls; }) == 2);
}
