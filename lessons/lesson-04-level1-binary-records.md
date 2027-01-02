# Lesson 4: Binary record aur byte order

Message ko raw bytes ke roop mein file mein rakhna hai. Har record ke aage
length prefix hoga, taaki reader ko pata chale agla message kitne bytes ka hai.

## 1. Level 1 record layout

Level 1 ke temporary record layout:

```text
[4-byte message length][message bytes]
```

Misal, message `"cat"` ke bytes:

```text
length = 3
payload = 63 61 74
```

File mein:

```text
00 00 00 03 63 61 74
```

Yahan length ko 4-byte unsigned integer maana hai. Is step mein length ko
explicitly byte-by-byte serialize karna hai, C++ `int` object ka raw memory dump
nahi karna.

Level 2 is header ko spec ke final form mein badlega:

```text
[u32 length][u32 CRC(length)][u32 CRC(payload)][payload]
```

Isliye Level 1 code ka goal file framing samajhna hai; final persistence format
Level 2 par verify/upgrade hoga.

## 2. Byte order kyun fixed honi chahiye

CPU architectures multi-byte integer bytes alag order mein rakh sakte hain.
Agar machine memory ko seedha file mein likhen, file machine-dependent ho sakti
hai.

Hum big-endian use karenge: sabse important (high-value) byte pehle.

Number `3` as unsigned 32-bit:

```text
hex integer: 0x00000003
big-endian:  00 00 00 03
```

Encoding logic:

```text
byte 0 = (value >> 24) & 0xff
byte 1 = (value >> 16) & 0xff
byte 2 = (value >>  8) & 0xff
byte 3 =  value        & 0xff
```

`>>` right-shift karta hai; `& 0xff` sirf ek byte ke bits rakhta hai. Reader
reverse direction mein bytes combine karega.

## 3. Bytes aur text same cheez nahi

`std::string` bytes store kar sakta hai, sirf printable text nahi. Example:

```cpp
std::string message{"A\0B", 3};
```

Iski length 3 hai, chahe beech mein zero byte ho. Isliye file write/read mein
`message.size()` use karo; null-terminated C string functions par rely mat karo.

Empty message ki length zero hai. Reader ko length prefix milne ke baad
zero-length payload ko valid message ke roop mein samajhna hoga.

## 4. Max size aur conversion

Project spec ka limit 1 MB per message hai. Is lesson mein ise 1,000,000 bytes
maana jayega. Length file mein `u32` hogi, lekin max-size check phir bhi useful hai:

- invalid/accidental large input jaldi reject hota hai;
- file format contract clear rehta hai;
- future network layer ke saath same limit use kar sakte hain.

`std::string_view::size()` ka type `std::size_t` hai. File header `u32` hai.
Pehle size limit validate karo, uske baad hi narrowing conversion safe hai.

## 5. Write ordering

Append ki mental sequence:

```text
validate length
open file in binary append mode
write 4 length bytes
write exactly message.size() payload bytes
check stream/write status
only then advance next record offset
```

File open ya write fail ho to exception/error do. Offset ko pehle increment
karna internal state ko file se aage chhod sakta hai.

## 6. Read ka future sequence

Read `offset` record number leta hai. Is Level 1 design mein sequential scan
karna seedha tareeqa hai:

```text
record_index = 0
repeat:
    read 4-byte length
    read that many payload bytes
    if record_index == requested offset: return payload
    record_index++
EOF before requested record -> nullopt
```

File ke beech mein truncation/corruption mile to use "offset does not exist"
samajh ke chup mat karo. Ye I/O/data error hai. Tail recovery aur CRC ka sahi
behavior Level 2 ka kaam hai.
