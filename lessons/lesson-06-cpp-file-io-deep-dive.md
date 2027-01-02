# Lesson 6: C++ file I/O ko andar se samjho

Ye lesson `FileLog` ke constructor aur `append` se pehle C++ file I/O ke tools
samjhata hai. Goal syntax yaad karna nahi, har operation ka reason samajhna hai.

## 1. File aur stream ka mental model

File disk par bytes ka sequence hai:

```text
byte 0, byte 1, byte 2, ...
```

C++ stream ek interface hai jiske through program bytes file mein bhejta ya
file se leta hai. Output ke liye `<fstream>` ka `std::ofstream` use hota hai:

```cpp
#include <fstream>

std::ofstream output;
```

`output` khud file ka data nahi hai. Ye C++ object hai jo file kholne, bytes
likhne, aur error state track karne mein madad karta hai.

## 2. Open modes: binary aur append

File output ko aise open karna hai:

```cpp
std::ofstream output(path, std::ios::binary | std::ios::app);
```

Is expression ke parts:

- `std::ofstream`: output file stream type.
- `path`: file ka path.
- `std::ios::binary`: bytes ko text-file newline conversion ke bina write karo.
- `std::ios::app`: har write ko file ke end par bhejo.
- `|`: mode flags combine karta hai; yahan iska matlab bitwise OR hai.

Binary mode important kyun? Kuch platforms text mode mein newline bytes ko
convert karte hain. Length-prefixed format ko exact byte values chahiye, text
conversion nahi.

Append mode important kyun? Har naya record pichhle record ke baad jana chahiye.
Is mode se purani file truncate nahi hoti. Lekin Level 1 sirf fresh/empty file
ke liye hai; non-empty file se offset numbering reload karna Level 2 ka kaam hai.
Test ko fresh temporary path use karna chahiye.

File open fail ho sakta hai—for example parent directory missing, permission
denied, disk issue. Isliye stream check karo:

```cpp
if (!output) {
    // report an I/O error (throw an exception in this project)
}
```

`!output` ka matlab stream ki state failure hai; iska matlab "file empty" nahi.

## 3. RAII: object lifetime aur file close

`std::ofstream` RAII follow karta hai:

1. object construct/open hota hai;
2. object scope mein rehta hai aur writes karta hai;
3. scope se bahar jaate waqt destructor file close karta hai.

```cpp
{
    std::ofstream output(path, std::ios::binary | std::ios::app);
    // write while output is alive
} // destructor closes the file here
```

RAII ka matlab resource (file handle) ko C++ object own karta hai aur object
life ke end par release karta hai. Normal code mein manual `close()` bhoolne ka
risk kam hota hai.

File close hona `fsync` ke barabar nahi. Level 1 stream close/flush se data
write path complete karta hai; power-loss durability aur `fsync` Level 2 mein
padhenge. Stream ke destructor mein late write error ko report karna aasaan
nahi, isliye Level 1 mein explicit `flush()` karke uske baad stream state check
karna useful hai.

## 4. Text insertion vs raw byte write

Ye text formatting operator hai:

```cpp
output << 3;
```

Ye file mein number ka printable text `"3"` likhta hai. Humein 4-byte binary
header chahiye, isliye formatted insertion use nahi karni.

Raw write ka API:

```cpp
output.write(pointer_to_bytes, number_of_bytes);
```

- pehla argument `const char*` hota hai;
- doosra argument bytes ki count, type `std::streamsize`;
- exact bytes likhe jaate hain, koi number-to-text formatting nahi.

Payload ke liye `std::string_view` ke paas `.data()` pointer aur `.size()` byte
count hai. Pointer ko valid memory par point karna aur count ko us buffer ki
actual length tak rakhna caller ki responsibility hai.

Embedded zero byte bhi normal payload byte hai. `write()` us par stop nahi
karta, kyunki usse explicit byte count diya gaya hai. C function `strlen()`
null byte par rukta hai, isliye arbitrary message bytes ke liye woh wrong tool
hai.

## 5. Length ko fixed-width byte array banana

File format ko exactly 4-byte unsigned length chahiye. C++ `int` ka size ya
memory byte order assume nahi karna. Pehle `std::uint32_t` length, phir
big-endian bytes banao:

```text
byte 0 = (length >> 24) & 0xff
byte 1 = (length >> 16) & 0xff
byte 2 = (length >>  8) & 0xff
byte 3 =  length        & 0xff
```

Temporary header ke liye C++ container:

```cpp
#include <array>

std::array<unsigned char, 4> header{};
```

- `std::array<T, N>` fixed-size `N` elements rakhta hai.
- `{}` sab bytes ko zero-initialize karta hai.
- `unsigned char` har byte ke 0..255 values ko represent kar sakta hai.

`ofstream::write` specifically `const char*` mangta hai. Unsigned-char array
ke object representation ko read-only `const char*` ke through pass karna
byte-writing ka common C++ technique hai. C++ object representation ko
`char`/`unsigned char` bytes ke roop mein access karne deta hai.

`reinterpret_cast` agar use ho to uska purpose sirf pointer type ko file API ki
expected type se match karna hai—data ko integer ya string mein convert karna
nahi. Is cast ko payload lifetime ya header size badalne ke liye kabhi use nahi
karna.

Alternative `std::byte` bhi byte data model karta hai, lekin `ostream::write`
`char*` leta hai; beginner implementation mein `unsigned char` ka header
seedha samajhna aasaan hai.

## 6. Size types aur narrowing conversion

`message.size()` ka type `std::size_t` hai. Ye memory/container sizes ke liye
unsigned type hai. File header `std::uint32_t` hai, jo exactly 32-bit unsigned
integer hai.

Bade type se chhote type mein conversion ko narrowing kehte hain:

```text
size_t -> uint32_t
```

Agar value `uint32_t` mein fit nahi hui, high bits lost ho sakte hain. Isliye
sahi sequence:

1. message ko project max size se compare karo;
2. invalid size par error do;
3. validation ke baad `uint32_t` mein convert karo.

Limit `1,000,000` bytes hai, jo `uint32_t` maximum se chhoti hai. Validation ke
baad conversion safe hai. Sirf compiler cast warning chupane ke liye conversion
mat karo.

## 7. Exceptions, return values, aur stream state

API ka return type:

```cpp
std::uint64_t append(std::string_view message);
```

Ye record offset return karta hai. Is type mein "I/O failed" represent karne ka
separate value nahi. Project convention: invalid message size ya file error par
exception throw karo; real offset kabhi jhooth-moot return mat karo.

Stream mein:

```cpp
output.write(data, count);
output.flush();
if (!output) {
    // write/flush failed
}
```

- `write()` stream ko fail state mein daal sakta hai.
- `flush()` C++ stream buffer ka pending data underlying output tak push karta
  hai.
- Flush ke baad bhi hardware power-loss guarantee nahi; `fsync` alag syscall hai.
- Failure check ke bina `next_offset_++` karne par memory state disk se aage
  nikal sakti hai.

Ek header write aur payload write do operations hain. Agar pehla success aur
doosra fail ho, file mein incomplete tail ho sakta hai. Level 1 mein humein
failure report karna hai; crash ke baad incomplete tail recover karna Level 2
ka kaam hai.

## 8. `path_`, member initializer, aur constructor

Header mein:

```cpp
std::filesystem::path path_;
std::uint64_t next_offset_{};
```

- `path_` object ke saath path ki copy own karta hai.
- `next_offset_{}` zero initialization hai.
- trailing `_` project convention hai: member variables identify karne ke liye.

Constructor ko incoming path member mein store karna hai. Member initializer
list ki shape:

```cpp
FileLog::FileLog(std::filesystem::path path)
    : path_(/* path ko move ya copy karne ka choice */)
{
}
```

`:` ke baad member initializers aate hain; constructor body se pehle members
initialize hote hain. `std::move(path)` ownership transfer karne ka hint de
sakta hai, par uske liye `<utility>` include chahiye. Copy bhi valid hai aur
beginner Level 1 ke liye bilkul theek.

Constructor ke liye function declaration class ke andar hai. Definition mein
`FileLog::` isliye likhte hain kyunki method class ke namespace/scope se belong
karta hai:

```cpp
ReturnType FileLog::method_name(parameters)
{
    // body
}
```

## 9. `append` ke body ka execution map

Full solution ke bajay, apna body is order mein design karo:

```text
1. reject message above the max size
2. make a 32-bit length after validation
3. encode it to 4 big-endian bytes
4. open output in binary + append mode
5. verify open succeeded
6. save current next_offset_ as the offset to return
7. write header, then payload
8. flush, then verify stream state
9. increment next_offset_ only after success
10. return the saved offset
```

Questions to ask while coding:

- Agar `message` empty ho, kya `write(data, 0)` valid hai? Kya record mein
  length header phir bhi hona chahiye?
- Agar file open fail ho, `next_offset_` change hona chahiye?
- Agar payload write fail ho, kya caller ko offset milna chahiye?
- `append` ko source string ka pointer store karna chahiye, ya bytes turant file
  mein copy karne chahiye?

## 10. CMake mein implementation file jodna

Class declaration header mein hona compile ke liye kaafi nahi; constructor aur
append ke definitions bhi link honi chahiye. `src/file_log.cpp` ko `pulse`
target ki source list mein add karna hoga:

```cmake
add_executable(pulse
    main.cpp
    file_log.cpp
)
```

Header ko CMake source list mein add karna aam taur par required nahi; compiler
`#include "file_log.hpp"` ke through padhta hai. Header ko list mein dikhana IDE
visibility ke liye optional hai.

Test target ko implementation dene ke liye ya to `file_log.cpp` us test
executable mein bhi compile karo, ya common library target banao. Is first
exercise ke liye simplest approach use karna hai, abstraction add nahi karni.

## 11. Tumhara current coding step

1. `src/file_log.cpp` file banao.
2. `FileLog` constructor define karke `path_` initialize karo.
3. `append` ka body likho; `read` abhi undefined reh sakta hai jab tak usse
   call/link nahi karte.
4. `src/CMakeLists.txt` mein implementation file ko `pulse` executable mein add
   karo.
5. Build error aaye to exact message share karo—compiler aur linker errors
   alag cheez batate hain.

Pehle append body likho; main har line ka review karke explain karunga. Abhi
read implementation ya Level 2 recovery add mat karo.
