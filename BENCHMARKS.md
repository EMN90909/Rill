# Rill Benchmarks

Measured locally on Linux x86_64 using `noqeri run benchmarks/bench_rill.noqeri`.

## Suite Summary

| Benchmark | Iterations | Total Operations | Status |
|---|---|---|---|
| `runtime_spawn_drive` | 100,000 | 100,000 task spawns + drives | OK |
| `mpsc_throughput` | 200,000 | 200,000 bounded MPSC send/recv pairs | OK |
| `async_mutex` | 200,000 | 200,000 `AsyncMutex` try-lock/unlock pairs | OK |
| `timer_wheel` | 50,000 | 50,000 `TimerWheel` schedule/advance/poll cycles | OK |

## Timing

- **Total wall time (`real`)**: `15.152s`
- **User CPU time (`user`)**: `15.074s`
- **System CPU time (`sys`)**: `0.020s`
- **Aggregate throughput**: ~36,300 ops/sec (interpreted `noqeri run` mode)
