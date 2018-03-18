# Circuit Breaker in C++

**Pattern type:** Resilience (fault tolerance).

For serial callers, count consecutive failures and refuse calls during cooldown. A failed trial restarts the timer; a successful one resets the count. Inject a monotonic clock for repeatable tests.

## Design tradeoff

The breaker gives a dependency time to recover. Threshold and cooldown determine how soon callers can retry.

## Big O complexity

For bounded-size results and callables, each call adds O(1) work and the breaker stores O(1) state.

## Run with C++17

```sh
c++ -std=c++17 -pthread demo.cpp -o demo
./demo
c++ -std=c++17 -pthread tests.cpp -o tests
./tests
```

Example output

```text
Service failed
Circuit open
Recovered
```
