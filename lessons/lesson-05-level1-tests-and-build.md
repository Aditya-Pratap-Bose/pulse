# Lesson 5: Level 1 test aur build connection

File code compile karwana hi kaafi nahi; test ko file par actual message likhkar
wapas padhna hai.

## 1. Expected test

Level 1 completion ke liye test ko:

1. fresh temporary file path choose karna hai;
2. ek `FileLog` banana hai;
3. teen alag messages append karne hain;
4. returned offsets `0`, `1`, `2` check karne hain;
5. teeno offsets se read karke exact same bytes compare karne hain;
6. test ke baad temporary file remove karni hai.

Useful edge cases: empty message aur embedded zero byte. Ye check karte hain ki
code string ko C-style null-terminated text nahi samajh raha.

Temporary test path ko fixed shared file mat banao; parallel/repeated test run
mein purana data confuse kar sakta hai. C++ standard filesystem se unique-ish
test path bana sakte hain, ya test-specific temp folder use kar sakte hain.

## 2. Files ka role

```text
src/file_log.hpp       -> FileLog API declarations
src/file_log.cpp       -> method definitions
tests/file_log_test.cpp -> disk behavior test
```

- `.hpp` compiler ko class/function declarations batata hai.
- `.cpp` actual method bodies rakhta hai.
- Test file `FileLog` ko use karke externally visible behavior verify karti hai.

## 3. CMake target integration

`src/CMakeLists.txt` mein `file_log.cpp` ko `pulse` target source list mein
add karna hoga. Test ke liye separate executable hoga aur `add_test()` se CTest
mein register hoga.

Ye difference yaad rakho:

```text
add_executable -> source compile/link karke program banata hai
add_test       -> CTest ko batata hai kaunsa program test ke roop mein chalana hai
```

Implementation ke baad validation:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Native code ke liye sanitizer build bhi:

```bash
cmake -S . -B build-asan \
  -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer" \
  -DCMAKE_EXE_LINKER_FLAGS="-fsanitize=address,undefined"
cmake --build build-asan
ctest --test-dir build-asan --output-on-failure
```

## 4. Is level mein kya nahi karna

- Restart/recovery implementation nahi (Level 2).
- CRC nahi (Level 2).
- TCP ya client/server nahi (Level 3).
- Third-party broker library nahi.
- `next_offset_` correctness ke liye concurrency nahi; threads Level 5.

Har level ka focus chhota rakhne se ek waqt par ek naya concept samajh aata hai.
