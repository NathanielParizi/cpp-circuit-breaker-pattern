#pragma once

#include <functional>
#include <cstdint>
#include <stdexcept>

namespace example {

struct CircuitOpen : std::runtime_error {
    CircuitOpen() : std::runtime_error("Circuit open") {}
};
class Breaker {
    int threshold, failures = 0;
    std::int64_t cooldown, opened_at = 0;
    std::function<std::int64_t()> clock;
public:
    Breaker(int limit, std::int64_t delay, std::function<std::int64_t()> now)
        : threshold(limit), cooldown(delay), clock(now) {
        if (limit < 1 || delay < 0) throw std::invalid_argument("Invalid breaker configuration");
    }
    template<class Operation>
    auto call(Operation operation) {
        if (failures == threshold && clock() - opened_at < cooldown) throw CircuitOpen();
        try {
            auto result = operation();
            failures = 0;
            return result;
        } catch (...) {
            if (failures < threshold) ++failures;
            if (failures == threshold) opened_at = clock();
            throw;
        }
    }
};

} // namespace example
