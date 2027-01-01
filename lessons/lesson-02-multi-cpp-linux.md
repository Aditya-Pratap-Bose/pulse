# Lesson 2: Multiple C++ files, linking, Linux, aur Codespaces

Abhi project mein ek `.cpp` executable aur ek test `.cpp` executable hai. Pulse
grow hoga to log, CRC, network, aur partition code multiple files mein split
honge.

## 1. Ek executable ke multiple `.cpp`

Future src target kuch aisa ho sakta hai:

```cmake
add_executable(pulse
    main.cpp
    disk_log.cpp
)
```

Har source file ek unit hai:

```text
main.cpp       -> compile -> main.cpp.o
disk_log.cpp   -> compile -> disk_log.cpp.o
                             |
                             +--> linker -> pulse
```

Multiple source CMake list mein comma nahi, sirf separate lines ya arguments
dalte hain:

```cmake
add_executable(pulse
    main.cpp
    disk_log.cpp
    network.cpp
)
```

## 2. Header aur implementation ka split

Example declaration [conceptual]:

```cpp
// disk_log.hpp
#pragma once

#include <cstdint>
#include <optional>
#include <string>

std::optional<std::string> read_record(std::uint64_t offset);
```

```cpp
// disk_log.cpp
#include "disk_log.hpp"

std::optional<std::string> read_record(std::uint64_t offset)
{
    // implementation later
    return std::nullopt;
}
```

- Header: public type aur function declarations.
- `.cpp`: declarations ki implementation.
- `#include "disk_log.hpp"` cpp ko compiler ko declaration deta hai.
- `#pragma once` same header ko ek translation unit mein multiple baar include
  hone se bacha sakta hai.

Har `.cpp` jo header use karega independently compile hota hai. Agar `.hpp`
badal gaya, header include karne wale relevant `.cpp` files rebuild honge.

## 3. Linking aur unresolved symbols

Agar `main.cpp` call kare:

```cpp
read_record(3);
```

To compiler ko `read_record` ka declaration chahiye. Linker ko actual function
machine code chahiye.

Common errors:

```text
not declared in scope
```

Means declaration/include missing hai ya function name wrong hai.

```text
undefined reference to read_record(...)
```

Means declaration mil gayi, implementation/link target missing hai.

Pulse target mein implementation `.cpp` CMake target list mein hona chahiye.

## 4. CMake library target

Project bade hone par library split clean hota hai:

```cmake
add_library(pulse_core
    disk_log.cpp
)

target_include_directories(pulse_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(pulse main.cpp)
target_link_libraries(pulse PRIVATE pulse_core)
```

- `add_library`: reusable compiled module target.
- `target_include_directories`: include search path.
- `PUBLIC`: library aur uske consumers dono ko include path.
- `target_link_libraries`: executable ko library se link karna.
- `PRIVATE`: executable ko implementation dependency; downstream library users
  ko expose nahi.

Abhi yeh architecture future planning hai. Level 1 ke liye isse pehle simple
function split decide karna hoga.

## 5. Linux aur POSIX ka role

Pulse `fsync`, sockets, signals, aur later `epoll` seek karta hai. Linux inka
direct POSIX/Linux API surface deta hai.

Examples:

- File crash/durability: `open`, `write`, `fsync`
- TCP server: `socket`, `bind`, `listen`, `accept`, `send`, `recv`
- High concurrency: `poll` or later `epoll`
- Thread race checking: sanitizer/workflow

Linux kyun useful hai:

1. Broker concepts operating-system APIs ke saath closely map hote hain.
2. Compiler aur build tools standard workspace mein available hain.
3. ASan/UBSan/TSan tooling Linux environment mein easy.
4. `strace`, `perf`, `/proc`, aur debugging tools later useful hain.
5. Codespaces already Linux environment deta hai, local OS mismatch nahi.

## 6. Codespaces vs ordinary folder

Codespaces ek temporary cloud VM/workspace hai. VS Code browser ya desktop se
connect karta hai. Repo GitHub par hai; `/workspaces/pulse` Linux filesystem par
open hai.

Stop karne se:

- GitHub par pushed commits aayenge.
- `lessons/` files Github par readable hain.
- Normal `build/` aur local-only generated state auto-likely lost/ignored hoga.
- Source, commit, aur docs persistent Git history mein rahenge.

Isliye generated `build/` commit nahi hota aur source/documentation commit hoti
hai.

## 7. Terminal mental model

Terminal commands currently `bash` shell mein:

```bash
pwd
ls
g++ --version
cmake --version
```

- `pwd`: current directory.
- `ls`: current directory entries.
- `g++ --version`: compiler version.
- `cmake --version`: CMake version.

Pulse context mein current directory `/workspaces/pulse` hai:

```text
shell process
  -> current directory /workspaces/pulse
  -> cmake -S . -B build
  -> source "." = /workspaces/pulse
  -> build folder "/workspaces/pulse/build"
```

## 8. Small self-check

Multiple `.cpp` hone par:

1. CMake target list mein har source file add hoti hai ya library target link hota hai.
2. Header declaration `.cpp` implementation se match karti hai.
3. Linker ko implementation milti hai.
4. Linux API use karte waqt POSIX behavior aur partial I/O handle karna padta hai.
5. `build/` generated hai aur source repo mein commit nahi hota.
