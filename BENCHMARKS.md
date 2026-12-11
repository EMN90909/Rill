# Rill Benchmarks

Measured locally on Linux x86_64 using `noqeri run benchmarks/bench_rill.noqeri`.

## Suite Summary

| Benchmark | Iterations | Total Operations | Status |
|---|---|---|---|
| `runtime_spawn_drive` | 100,000 | 100,000 task spawns + drives | OK |
| `mpsc_throughput` | 200,000 | 200,000 bounded MPSC send/recv pairs | OK |
| `async_mutex` | 200,000 | 200,000 `AsyncMutex` try-lock/unlock pairs | OK |
| `timer_wheel` | 50,000 | 50,000 `TimerWheel` schedule/advance/poll cycles | OK |

## Timing (`noqeri run` interpreted baseline)

- **Total wall time (`real`)**: `15.152s`
- **Aggregate throughput**: ~36,300 ops/sec

## Timing (`noqeri build-exe --backend=llvm -O3 --thinlto` native, 5-run median)

- **`bench_rill.noqeri` (550,000 ops total)**: **`0.0412s`** (`time -p`: `0.04s`, ~**13.35M ops/sec**, **368x** speedup over interpreter, `774 KB` static single binary)
- **`test_1m_concurrent.noqeri` (1,000,000 concurrent ops)**: **`0.2151s`** (`time -p`: `0.21s`, ~**4.65M multi-primitive cycles/sec**, `774 KB` static single binary)

Includes capped 3x LIFO wake fast-path, `CoopBudget` (128-poll cooperative budget), and 61-tick periodic I/O poll cadence (`event_interval = 61`) enabled on every `Runtime` tick.
