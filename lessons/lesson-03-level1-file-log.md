# Lesson 3: Level 1 ka file log

Level 0 ne prove kiya ki project compile/test kar sakte hain. Level 1 mein
message ko file mein likhenge aur offset se wapas padhenge.

## 1. Log ka simple model

```text
append("hello") -> offset 0
append("world") -> offset 1
read(0)         -> "hello"
read(1)         -> "world"
```

Offset record number hai, byte position nahi. Byte positions variable-size
messages ki wajah se badalte rehte hain, lekin record number 0, 1, 2... hota hai.

Is level mein ek `FileLog` object ek nayi ya pehle se empty log file ke saath
use hoga. Existing-file reload, crash recovery, aur checksums Level 2 mein
aayenge. Is boundary se Level 1 simple rahega; Level 2 is behavior ko upgrade
karega. Level 1 constructor ko kisi existing non-empty file ko silently
truncate nahi karna chahiye.

## 2. API jo implement karna hai

[src/file_log.hpp](../src/file_log.hpp) mein declarations ready hain:

```cpp
class FileLog
{
public:
    explicit FileLog(std::filesystem::path path);

    std::uint64_t append(std::string_view message);
    std::optional<std::string> read(std::uint64_t offset) const;

private:
    std::filesystem::path path_;
    std::uint64_t next_offset_{};
};
```

Line by line:

- `class FileLog`: log file aur uske operations ko ek object mein rakhta hai.
- `public`: caller ko ye API use karne deta hai.
- `explicit FileLog(path)`: file ka path leta hai. `explicit` accidental
  implicit path-to-log conversion rokta hai.
- `std::uint64_t append(...)`: message append karta hai, us message ka record
  offset return karta hai.
- `std::string_view`: input text ko copy kiye bina read-only view ke roop mein
  accept karta hai. `append` ko call ke dauran bytes consume/copy karne hain.
- `std::optional<std::string> read(...)`: offset exist kare to message, warna
  `std::nullopt`.
- `const` after `read`: read method object ke logical state ko change nahi karta.
- `private`: implementation details caller se hidden hain.
- `path_`: file ka naam/path store karta hai.
- `next_offset_`: next append ka record number; `{}` se zero initialize hota hai.

I/O fail ho to operation ko error raise/report karna chahiye—khali message ya
fake success return karke failure chhupana nahi.

## 3. Pehla implementation task

`src/file_log.cpp` banao aur abhi constructor aur `append` implement karo.
Constructor ka kaam supplied path ko `path_` mein rakhna hai; file ko truncate
nahi karna. Hint:

1. `message.size()` ko 1,000,000-byte maximum se compare karo.
2. File ko binary append mode mein open karo.
3. Current `next_offset_` ko local variable mein rakho.
4. Message record write karo (layout Lesson 4 mein).
5. Write successful hone ke baad `next_offset_` increment karo.
6. Purana offset return karo.

Error check ka important order: write fail hua to offset increment nahi hona
chahiye, aur caller ko success-shaped return nahi dena.

Abhi `read` ka body mat likho. Pehle constructor aur append review/build
karenge, phir read ka separate task.
