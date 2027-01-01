# Lesson 0: Pulse ka project aur build mental model

Is lesson ka goal repository ko "folder of random files" ki jagah ek
`source -> build -> test -> commit` pipeline ki tarah samajhna hai.

## 1. Abhi ka folder structure

```text
pulse/
├── CMakeLists.txt       # root build configuration
├── PULSE_SPEC.md        # project ka level-by-level requirement
├── README.md            # quick project entry point
├── DEVLOG.md            # decisions, commands, aur validation journal
├── lessons/             # Github par offline padne wali lessons
├── src/
│   ├── CMakeLists.txt   # pulse executable target
│   └── main.cpp         # pulse executable ka entry point
├── tests/
│   ├── CMakeLists.txt   # test executable aur CTest registration
│   └── smoke_test.cpp   # minimum test executable
└── build/               # CMake aur compiler dwara generated files
```

Important: source aur generated build files ko mix mat karo. Source files hum
edit karte hain. `build/` CMake aur compiler generate karte hain, isliye
[.gitignore](../.gitignore) se Git is folder ko ignore karta hai.

## 2. Root CMake se flow

[CMakeLists.txt](../CMakeLists.txt) project ka start point hai.
CMake ise aur subdirectory CMake files ko process karta hai:

```text
root CMakeLists.txt
        |
        +--> src/CMakeLists.txt -> pulse executable
        |
        +--> tests/CMakeLists.txt -> pulse_smoke_test executable
                                           |
                                           +--> CTest registration
```

Har step ka kaam alag hai:

1. CMake source aur target rules read karta hai.
2. Build system files generate karta hai, normally `build/` ke andar.
3. Compiler `.cpp` ko machine-readable object code mein compile karta hai.
4. Linker objects ko executable mein combine karta hai.
5. CTest executable ko launch karta hai aur result dekhta hai.

## 3. `main()` function

[src/main.cpp](../src/main.cpp) ka skeleton:

```cpp
int main()
{
    return 0;
}
```

- `int`: OS ko dene wali exit status ka data type.
- `main`: executable ka entry point.
- `{ ... }`: function body.
- `return 0`: success.
- Is stage par broker behavior intentionally nahi hai; Level 0 sirf pipeline
  prove karta hai.

Test executable ke `[tests/smoke_test.cpp](../tests/smoke_test.cpp)` mein bhi
same entry point convention hai:

```cpp
int main()
{
    return 0;
}
```

Iska `0` return CTest ko batata hai ki test process successfully exit hua.

## 4. Build aur test commands

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Line-by-line:

- `cmake`: CMake command-line tool.
- `-S .`: source directory current folder `.` hai.
- `-B build`: generated build files `build/` mein jayengi.
- `cmake --build build`: CMake ke generated build rules chalakar compile/link karega.
- `ctest`: CMake ka test runner.
- `--test-dir build`: test runner ko CTest metadata ke folder ka path.
- `--output-on-failure`: sirf failed test ka output dikhana.

## 5. Sanitizer verification

[.gitignore](../.gitignore) `build-*` folders ignore karta hai, isliye normal aur
sanitizer output alag folders mein ho sakte hain:

```bash
cmake -S . -B build-asan \
  -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer" \
  -DCMAKE_EXE_LINKER_FLAGS="-fsanitize=address,undefined"
cmake --build build-asan
ctest --test-dir build-asan --output-on-failure
```

- AddressSanitizer (ASan): out-of-bounds aur use-after-free jaise memory bugs.
- UndefinedBehaviorSanitizer (UBSan): undefined C++ behavior detect.
- `-fno-omit-frame-pointer`: crash diagnostic mein readable call stack help karta hai.

Sanitizers current Level 0 ke liye extra verification hain. Level 5 se
ThreadSanitizer bhi add hoga.

## 6. Level 0 done check

Tumhe ye explain kar pana chahiye:

1. CMake source se build plan kahan se padhta hai.
2. `src/` aur `tests/` separate executable targets kyun hain.
3. Build folder generated files kyun contain karta hai.
4. `main()` se `0` ka kya meaning hai.
5. CTest actual test function nahi, test process ko launch karta hai.
