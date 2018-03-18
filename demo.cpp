#include "pattern.hpp"
#include <iostream>

int main() {
    using namespace example;
    std::int64_t now = 0;
    Breaker breaker(1, 10, [&] { return now; });
    try { breaker.call([]() -> int { throw std::runtime_error("Service failed"); }); }
    catch (const std::runtime_error& e) { std::cout << e.what() << '\n'; }
    try { breaker.call([] { return 1; }); }
    catch (const CircuitOpen& e) { std::cout << e.what() << '\n'; }
    now = 10;
    std::cout << breaker.call([] { return "Recovered"; }) << '\n';
}
