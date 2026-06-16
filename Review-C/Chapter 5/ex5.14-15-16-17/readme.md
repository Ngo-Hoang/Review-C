# Review Chapter 5 — Pointers to Functions (5.11)

# 5.11 Pointers to Functions

## Function Pointer là gì?

Trong C, ta có thể lưu “địa chỉ của hàm” vào biến.

Ví dụ:

```c id="f1m8q2"
int (*cmp)(const char *, const char *);
```

---

## Ý nghĩa

```text id="k7m2q5"
cmp là pointer tới hàm
```

Hàm đó nhận:

* 2 chuỗi
* trả về int

---

## Ví dụ sử dụng

```c id="q4m8x1"
(*cmp)(a, b)
```

hoặc:

```c id="v7m2q4"
cmp(a, b)
```

---

# Tại sao cần function pointer?

## Vì muốn “đổi cách so sánh động”

Ví dụ:

* so sánh chữ
* so sánh số
* so sánh không phân biệt hoa thường
* so sánh theo field

---

# Đây là core idea của Chapter 5

```text id="p8m1q7"
tách thuật toán sort khỏi logic so sánh
```

---

# Áp dụng vào các bài e14 → e17

---

# e14 — sort + numeric + reverse

## Ý tưởng

```text id="m5q8x2"
cmp = strcmp hoặc numcmp
```

---

## Function pointer

```c id="r2m7q5"
my_qsort(..., int (*comp)(...))
```

---

## Compile

```bash id="a8m1q5"
gcc e14.c -o e14
```

## Run

```bash id="b7m2q4"
./e14 -n -r
```

---

# e15 — thêm fold case (-f)

## Ý tưởng

Tạo thêm comparator:

```c id="c5m8q2"
foldstrcmp()
```

---

## Function pointer chọn runtime

```c id="d7m1q4"
comp = foldstrcmp;
```

---

## Compile

```bash id="e8m2q5"
gcc e15.c -o e15
```

## Run

```bash id="f1m7q2"
./e15 -f
```

---

# e16 — directory order (-d)

## Ý tưởng

Comparator filter ký tự:

```text id="g5m8q1"
chỉ giữ:
- chữ
- số
- space
```

---

## Function pointer vẫn dùng chung

```c id="h7m2q5"
my_qsort(..., charcmp)
```

---

## Compile

```bash id="i8m1q4"
gcc e16.c -o e16
```

## Run

```bash id="j5m7q2"
./e16 -d -f
```

---

# e17 — sort theo field (-k)

## Ý tưởng nâng cao nhất

```text id="k8m2q5"
function pointer + key extraction
```

---

## Flow

```
line → get_field() → key → cmp(key1, key2)
```

---

## Function pointer vẫn giữ qsort generic

```c id="l7m1q4"
my_qsort(char *v[], ...)
```

---

## Compile

```bash id="m8q2q5"
gcc e17.c -o e17
```

## Run

```bash id="n1m7q4"
./e17 -k2 -n
```

---

# Tổng hợp tư duy Chapter 5.11

## 1. Sort engine tách khỏi compare logic

```text id="o5m8q2"
qsort = generic engine
```

---

## 2. Function pointer quyết định behavior

```text id="p7m1q4"
cmp = plug-in behavior
```

---

## 3. Một thuật toán, nhiều chiến lược

| Option | Comparator   |
| ------ | ------------ |
| -n     | numcmp       |
| -f     | foldstrcmp   |
| -d     | filtered cmp |
| -k     | field cmp    |

---

# Mối liên hệ e14 → e17

## e14

```text id="q8m2q5"
basic function pointer
```

---

## e15

```text id="r1m7q4"
case-insensitive compare
```

---

## e16

```text id="s5m8q2"
filtered compare (directory mode)
```

---

## e17

```text id="t7m1q4"
field-based comparison engine
```

---

# Compile toàn bộ

```bash id="u8m2q5"
gcc e14.c -o e14
gcc e15.c -o e15
gcc e16.c -o e16
gcc e17.c -o e17
```

---

# Run examples

## e14

```bash id="v1m7q4"
./e14 -n -r
```

## e15

```bash id="w5m8q2"
./e15 -f
```

## e16

```bash id="x7m1q4"
./e16 -d -f
```

## e17

```bash id="y8m2q5"
./e17 -k2 -n
```

---

# Kết luận quan trọng

Chapter 5.11 cho thấy:

```text id="z1m7q4"
C biến function thành “data”
```

---

## Hệ quả cực lớn

* viết generic algorithm
* plug-in behavior
* runtime strategy selection

---

## Đây là nền tảng của:

* qsort trong stdlib
* callback system
* event-driven programming
* kernel hooks
* networking stack

