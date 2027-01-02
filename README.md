# Pulse

Pulse is a learning implementation of a small, single-node, Kafka-inspired C++20
message broker. It is not a Kafka, NATS, or Redpanda replacement.

Development follows one level at a time; see [PULSE_SPEC.md](PULSE_SPEC.md) for
the requirements and [DEVLOG.md](DEVLOG.md) for the indexed project journal.

## Lessons

Read the project lessons in small, GitHub-friendly parts:

- [Lesson 0: Repository and build mental model](lessons/lesson-00-project-and-build.md)
- [Lesson 1: CMake syntax and target flow](lessons/lesson-01-cmake.md)
- [Lesson 2: C++ files, linking, Linux, and Codespaces](lessons/lesson-02-multi-cpp-linux.md)
- [Lesson 3: Level 1 file-log API](lessons/lesson-03-level1-file-log.md)
- [Lesson 4: Binary records and byte order](lessons/lesson-04-level1-binary-records.md)
- [Lesson 5: Level 1 tests and build integration](lessons/lesson-05-level1-tests-and-build.md)
- [Lesson 6: C++ file I/O deep dive](lessons/lesson-06-cpp-file-io-deep-dive.md)

## Build and test

Run from the Codespaces terminal (Linux):

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Build and test results are recorded in `DEVLOG.md`. The broker is intended to
listen on localhost in v1; do not expose it to the internet.
