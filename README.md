# Pulse

Pulse is a learning implementation of a small, single-node, Kafka-inspired C++20
message broker. It is not a Kafka, NATS, or Redpanda replacement.

Development follows one level at a time; see [PULSE_SPEC.md](PULSE_SPEC.md) for
the requirements and [DEVLOG.md](DEVLOG.md) for the indexed project journal.

## Build and test

Run from the Codespaces terminal (Linux):

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Build and test results are recorded in `DEVLOG.md`. The broker is intended to
listen on localhost in v1; do not expose it to the internet.
