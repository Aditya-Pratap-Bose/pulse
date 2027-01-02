# Pulse Project Journal

One indexed journal for the important project decisions, learning, work, and
validation. This is a useful summary, not a verbatim chat transcript.

## Index

- [1. Goal and scope](#1-goal-and-scope)
- [2. Direction and boundaries](#2-direction-and-boundaries)
- [3. Environment and workflow](#3-environment-and-workflow)
- [4. Work completed](#4-work-completed)
- [5. Level 0 learning notes](#5-level-0-learning-notes)
- [6. Next steps](#6-next-steps)
- [7. Level 0 validation](#7-level-0-validation)
- [8. Lessons reading library](#8-lessons-reading-library)
- [9. Level 1 start](#9-level-1-start)
- [10. Level 1 file I/O study](#10-level-1-file-io-study)

## 1. Goal and scope

**Started:** 2027-01-01

Pulse is a single-node, Kafka-inspired C++20 message broker built to learn how
logs, recovery, networking, and concurrency work. It is an educational project,
not a Kafka, NATS, Redpanda, or production HFT replacement.

The user knows a little C++. Teach in simple Hinglish, explain the idea before
implementation, give signatures/hints, and let the user try code first. Work on
one level at a time; don't proceed until its checks pass and the user agrees.
After each completed level, ask three learning questions and update this journal.

## 2. Direction and boundaries

**Career interest:** Quant development/research, with C++, OS, networking,
low-latency concepts, and market systems as interests.

**Possible later integration demo:** a paper-trading game/system:

```text
players or bots -> Pulse -> matching engine -> Pulse -> P&L/leaderboard
```

Pulse stores/replays events; a matching engine handles orders. This can
demonstrate a real problem and connect to order books, replay, and paper trading.
It does not make Pulse suitable for the latency-critical HFT hot path. Build the
broker first; only plan this integration after the broker levels are complete.

Other discussed directions: PulseJudge and a 3D Unreal game were not selected as
the current project focus. Kafka/NATS are useful industry systems to learn and
compare, but Pulse is for learning their underlying ideas. Advanced statistics,
linear algebra, real brokerage integration, HFT infrastructure, FPGA, and
kernel-bypass systems require separate study.

## 3. Environment and workflow

- Use GitHub for source history and Codespaces for a ready-to-use Linux terminal.
- The user chose Codespaces to learn Linux there rather than setting up WSL now.
- WSL components and Ubuntu installation were attempted on the Windows laptop,
  but activation requires a reboot; the user then chose to use Codespaces.
- No Ubuntu compiler/CMake setup or Codespaces build has been verified yet.
- Keep CMake build outputs ignored; don't commit build artifacts.
- Explain commands before asking the user to run them and record meaningful
  results here.
- The laptop is an i7-8550U with 8 GB RAM and HDD; later benchmark reports should
  state machine and environment details.

## 4. Work completed

### 2027-01-01 — Initial repository

- Created a CMake C++20 project with `src/` and `tests/`.
- Added a `pulse` executable target and a CTest smoke-test target.
- Added `.gitignore`, a short README, this journal, and Copilot project guidance.
- Added `PULSE_SPEC.md` with the original level-by-level broker requirements.
- Initialized Git.
- Initial commits created locally:
  - `51d75be` — `Create Pulse Level 0 scaffold and documentation`
  - `24eb958` — `Document Level 0 learning mode`
- These commits have not been pushed by the assistant.

### Environment checks

- `git --version` succeeded in Windows PowerShell.
- `cmake --version` failed because CMake is not installed/available there.
- WSL was initially unavailable.
- `wsl --install -d Ubuntu-24.04` failed because that distribution name was not
  in the local WSL catalog.
- `wsl --install -d Ubuntu` installed WSL components and Ubuntu, then reported
  that a reboot is required. The restart did not complete in this session.
- User chose Codespaces instead; continue there when available.

### Documentation cleanup

- Consolidated the project/learning journal into this file.
- Removed redundant `SESSION_LOG.md` and `ROADMAP.md`.
- Kept `PULSE_SPEC.md` for stable requirements and `README.md` for a short
  project introduction/build commands.
- `.gitignore` is for generated files, not project documentation.

## 5. Level 0 learning notes

Level 0 is about understanding the build/test pipeline, not implementing broker
behavior yet.

- `CMakeLists.txt` describes targets and how source files are built.
- `pulse` is the application executable.
- `pulse_smoke_test` is a small executable used to check the test pipeline.
- `enable_testing()` and `add_test(...)` register that executable with CTest.
- In C++, returning `0` from `main()` means success; a non-zero result means
  failure.

Current source files contain only minimal `main()` functions. The student should
write/understand the first bodies before moving on. Level 0 is **not yet
validated**: CMake build and CTest have not run successfully.

## 6. Next steps

1. Start Level 1 only after the user confirms Level 0 is understood.
2. Explain the Level 1 append/read API before implementation.
3. Let the user write the first Level 1 function bodies before adding a full solution.

## 7. Level 0 validation

Validated on 2027-01-01 in the Codespaces Linux environment.

- CMake: 3.28.3
- C++ compiler: GNU 13.3.0
- Normal build and test:

  ```bash
  cmake -S . -B build
  cmake --build build
  ctest --test-dir build --output-on-failure
  ```

  Result: 1 test passed, 0 failed.

- AddressSanitizer and UndefinedBehaviorSanitizer build and test:

  ```bash
  cmake -S . -B build-asan \
    -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer" \
    -DCMAKE_EXE_LINKER_FLAGS="-fsanitize=address,undefined"
  cmake --build build-asan
  ctest --test-dir build-asan --output-on-failure
  ```

  Result: 1 test passed, 0 failed; no sanitizer diagnostics.

Level 0 done when means:

- CMake reads the project and creates the `pulse` and `pulse_smoke_test` targets.
- `cmake --build build` compiles and links them.
- CTest runs the registered smoke test and reports success.
- `main()` returns `0` to indicate success; a non-zero value indicates failure.

## 8. Lessons reading library

To allow the student to stop the Codespace and continue from GitHub, added
three beginner lessons under `lessons/`:

- `lesson-00-project-and-build.md`: repository layout, build pipeline,
  executables, CTest, exit codes, and sanitizer overview.
- `lesson-01-cmake.md`: CMake syntax, variables, targets, subdirectories,
  configure/build/test phases, and common CMake vocabulary.
- `lesson-02-multi-cpp-linux.md`: multiple `.cpp` compilation/linking, headers,
  unresolved-symbol concepts, library targets, POSIX/Linux motivation, and
  Codespaces persistence.

## 9. Level 1 start

Started on 2027-01-02 after Level 0 build and test passed.

- Added `src/file_log.hpp` as the Level 1 API-only starter; implementation
  bodies are intentionally left for the student to write and review.
- API: `append(std::string_view)` returns the next record number;
  `read(std::uint64_t)` returns a message or `std::nullopt`.
- Level 1 teaching format is `[u32 big-endian length][payload]`. Level 2 will
  add CRC fields and reload/recovery behavior per the stable spec.
- Added three lessons covering the API/task, binary layout/byte order, and
  tests/CMake integration.
- Next: student implements `append` first; review it before adding `read`, then
  implement and run focused tests with ASan/UBSan.

## 10. Level 1 file I/O study

Added `lessons/lesson-06-cpp-file-io-deep-dive.md` before asking for the first
implementation. It explains C++ streams, binary/append modes, RAII, raw writes,
fixed-width integer encoding, `size_t` conversion, stream errors, member
initialization, compile/link integration, and the append execution order.

No implementation body was added: the student is expected to write the
constructor and `append`, then receive a line-by-line review before `read`.
