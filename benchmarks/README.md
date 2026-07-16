# Performance Benchmarking Directory

This directory houses the benchmarking procedures, test parameters, results, and reporting templates for verifying the performance scalability, latency bounds, resource usage, and throughput limits of OpenGrill.

## Purpose
To establish performance baselines and verify that product upgrades (firmware, backend API, mobile UI, database queries) do not regress system performance or responsiveness.

## Contents
- **[firmware/](file:///home/clancy_mendonca/Prototype/OpenGrill/benchmarks/firmware/)**: Core execution cycles of control loops, SPI polling frequency limit, heap fragmentation tracking, and wake latency.
- **[backend/](file:///home/clancy_mendonca/Prototype/OpenGrill/benchmarks/backend/)**: API requests/sec limits, database query execution times, websocket message processing latency.
- **[mobile/](file:///home/clancy_mendonca/Prototype/OpenGrill/benchmarks/mobile/)**: React Native frame-rate (FPS) tracking, memory usage profile, startup/draw time limits.
- **[network/](file:///home/clancy_mendonca/Prototype/OpenGrill/benchmarks/network/)**: Wi-Fi handshake times, MQTT round-trip latency, packet drop tolerance thresholds.
- **[system/](file:///home/clancy_mendonca/Prototype/OpenGrill/benchmarks/system/)**: End-to-end telemetry pipeline latency profiles under stress.

## Naming Convention
- Benchmark Reports: `REP-BM-[FOLDER_PREFIX]_[description]_[date].md`
- Templates: `benchmark_template.md`

## Usage
Refer to templates inside each subfolder when conducting performance release testing.

## Future Expansion
Updated when automated benchmark runs are integrated directly into the CI/CD pipeline (GitHub Actions).
