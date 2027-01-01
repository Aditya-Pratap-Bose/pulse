# Pulse: a small message broker, built to learn

Pulse is a single-node, Kafka-inspired message broker in C++20. It is a learning implementation, not a Kafka, NATS or Redpanda replacement.

## Rules for the coding agent

1. I am a semester 2 student. I want to learn, not just receive code.
2. Work on ONE level at a time. Do not start the next until its "Done when" checks pass and I say so.
3. Before code, explain the idea in simple Hinglish. Then give me the function signatures and let me write the body first.
4. Review my code and give hints. Write a full solution only if I ask after trying.
5. No third-party library in the broker without asking me. A test library is fine.
6. After each level, ask me 3 questions about it and update DEVLOG.md with me.

## Stack

Linux or WSL2, C++20, CMake, g++ or clang++, Git. Run tests with `-fsanitize=address,undefined`. Use `-fsanitize=thread` from Level 5.

## Design decisions

- **Offset:** record number in a partition: 0, 1, 2...
- **Disk record:** `[u32 length][u32 CRC of length][u32 CRC of payload][payload]`, fixed byte order.
- **Recovery:** an incomplete last record is truncated. A CRC mismatch stops loading and reports an error; never silently delete or skip data.
- **Durability:** by default a produce is acknowledged after `write()` succeeds (survives a process crash, not power loss). `--fsync` syncs before acknowledging.
- **Network frame:** `[u32 length][u8 type][body]` over TCP. Handle partial reads and writes.
- **Limits:** max message 1 MB, max 100 records per fetch, max 100 connections.
- **Security:** listen on 127.0.0.1 by default. No TLS or auth in v1, so never expose it to the internet.

## Levels

| Level | Build | Learn | Done when |
|---|---|---|---|
| 0 | CMake project, one test | build system, compiler | clean clone builds with 2 commands |
| 1 | `append(message)`, `read(offset)` on a file | binary file I/O, byte order | 3 messages written, each read back correctly |
| 2 | Reload after restart, CRC, `--fsync` (POSIX I/O) | syscalls, page cache, crashes | `kill -9` test loses no acknowledged record; cut tail is recovered |
| 3 | TCP server and CLI client: produce, fetch | sockets, framing | split and joined packets are handled |
| 4 | Topics and partitions | data layout, hashing | data stays separate and survives restart |
| 5 | Many clients: threads first | mutex, races | 100 clients, no duplicate offsets, ThreadSanitizer clean |
| 6 | Benchmark, then improve (index, batching, `epoll`) | p50/p99, `perf`, CPU cache | before and after numbers with machine details |
| 7 | One demo app | integration | stop the consumer, send events, restart, nothing is missing |

The consumer saves its own next offset. A crash may cause a message to be processed twice, so the demo must ignore repeated event IDs.

## Demo (Level 7)

A fake player or bot sends paper-trading orders. A matching engine produces
trade events, Pulse stores and replays the event stream, and a leaderboard or
simple UI shows positions and P&L.

The trading demo is a later optional presentation of the broker. It does not
turn Pulse into an HFT or live-trading system.

## Not in v1

Replication, clustering, consumer groups, exactly-once, Kafka protocol compatibility, web dashboard, cloud deployment, game engine plugin, trading system.

## Repo from day one

`README.md` (what it is, how to run, guarantees, limits), `DEVLOG.md` (date, what broke, how I fixed it), `src/`, `tests/`, `bench/`. Commit after every working step.

## Start

Start with Level 0 only.
