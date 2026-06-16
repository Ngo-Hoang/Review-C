# Review Chapter 5 — Pointer và String Manipulation

# 5.3 Pointers and Arrays

## Mối quan hệ giữa Pointer và Array

Trong C, tên mảng có thể được xem như pointer tới phần tử đầu tiên.

Ví dụ:

```c id="y29v4r"
int a[5] = {10, 20, 30, 40, 50};
```

Tên mảng:

```c id="34mgw0"
a
```

thực chất tương đương:

```c id="o5o9op"
&a[0]
```

---

## Ví dụ Pointer truy cập Array

```c id="dz0qpf"
int *p = a;
```

Lúc này:

| Biểu thức | Giá trị |
| --------- | ------- |
| `a[0]`    | 10      |
| `*a`      | 10      |
| `p[0]`    | 10      |
| `*p`      | 10      |

---

## Pointer Arithmetic

```c id="h6h5n0"
*(p + 1)
```

tương đương:

```c id="n0nm9r"
a[1]
```

---

## Array Indexing thực chất là Pointer Arithmetic

```c id="j8c2ak"
a[i]
```

thực chất compiler hiểu là:

```c id="z7r0ol"
*(a + i)
```

Đây là nền tảng quan trọng của toàn bộ Chapter 5.

---

# 5.4 Address Arithmetic

## Pointer có thể cộng trừ

Ví dụ:

```c id="2h3m8x"
int a[5] = {10,20,30,40,50};
int *p = a;
```

---

## Di chuyển pointer

```c id="m6ul2o"
p++
```

Pointer sẽ chuyển sang phần tử kế tiếp.

---

## Ví dụ

```c id="jmn6r4"
printf("%d\n", *p);
p++;
printf("%d\n", *p);
```

Output:

```text id="mj2r1j"
10
20
```

---

## Compiler tự tính byte offset

Ví dụ:

```c id="yol8g4"
p + 1
```

không phải cộng thêm 1 byte.

Nếu `int` = 4 byte thì:

```text id="3c9ym7"
p + 1 -> tăng 4 byte
```

Compiler tự xử lý việc này.

---

## Trừ hai pointer

Ví dụ:

```c id="d4wq4x"
p - a
```

cho biết khoảng cách phần tử giữa hai địa chỉ.

---

## Ví dụ thực tế

Trong `getline`:

```c id="1m5c7j"
return s - start;
```

Ta lấy hiệu hai pointer để tính chiều dài string.

---

# 5.5 Character Pointers and Functions

## String trong C

String là mảng ký tự kết thúc bằng:

```c id="1cq7hf"
'\0'
```

Ví dụ:

```c id="g3kgch"
char s[] = "Hello";
```

Memory:

```text id="r9b9t6"
H e l l o \0
```

---

## Character Pointer

```c id="ld7r9z"
char *p = s;
```

`p` trỏ tới ký tự đầu tiên.

---

## Duyệt string bằng pointer

```c id="zzr0n8"
while (*p != '\0')
    p++;
```

---

## Copy string bằng pointer

Ví dụ cực nổi tiếng:

```c id="09f5pz"
while ((*s++ = *t++) != '\0')
    ;
```

Ý nghĩa:

1. copy ký tự
2. tăng pointer
3. kiểm tra đã tới `'\0'` chưa

---

## Vì sao pointer mạnh?

So với array indexing:

```c id="l7vsh0"
s[i]
```

pointer:

```c id="w04r8g"
*s++
```

* ngắn hơn
* nhanh hơn về mặt biểu diễn
* cực phổ biến trong thư viện chuẩn C

---

# Ứng dụng lý thuyết vào Exercise

# Exercise 5-3 — Pointer Version of strcat

## Ý tưởng

`strcat(s, t)`:

* tìm cuối string `s`
* copy toàn bộ `t` vào cuối

---

## Áp dụng Pointer Arithmetic

```c id="6w57a6"
while (*s != '\0')
    s++;
```

Di chuyển pointer tới cuối string.

---

## Copy string bằng Character Pointer

```c id="tr1mcz"
while ((*s++ = *t++) != '\0')
    ;
```

Đây là kỹ thuật pointer kinh điển trong C.

---

# Exercise 5-4 — strend

## Mục tiêu

Kiểm tra:

```text id="9qavl5"
t có nằm ở cuối s không
```

---

## Ý tưởng

1. tính độ dài `s`
2. tính độ dài `t`
3. di chuyển pointer của `s` tới vị trí:

```c id="dh0gqo"
len_s - len_t
```

4. so sánh từng ký tự

---

## Áp dụng Address Arithmetic

```c id="o1q76n"
s += (len_s - len_t);
```

Pointer được nhảy trực tiếp tới vùng cần kiểm tra.

---

# Exercise 5-5 — strncpy, strncat, strncmp

## Mục tiêu

Thao tác trên tối đa `n` ký tự.

---

# my_strncpy

## Ý tưởng

Copy từng ký tự:

```c id="zt19vl"
*s++ = *t++;
```

và giảm:

```c id="i4axkk"
n--
```

---

# my_strncat

## Ý tưởng

1. đi tới cuối `s`
2. append tối đa `n` ký tự của `t`

---

# my_strncmp

## Ý tưởng

So sánh từng ký tự:

```c id="h2d6fd"
*s == *t
```

Nếu khác:

```c id="6upkrx"
return *s - *t;
```

---

## Đây là cách strcmp hoạt động thật

Ví dụ:

```text id="n5gmfo"
A - B = -1
```

nên:

```text id="e4c8oh"
"A" < "B"
```

---

# Exercise 5-6 — Rewrite getline using pointers

## Ý tưởng

Thay vì:

```c id="f0pc6n"
s[i]
```

ta dùng:

```c id="9t6l8z"
*s
```

và tăng pointer:

```c id="pk4v4u"
s++
```

---

## Ghi dữ liệu vào memory

```c id="s9p3xw"
*s = c;
```

---

## Tính chiều dài string

```c id="cfk8w5"
return s - start;
```

Đây là ứng dụng trực tiếp của address arithmetic.

---

# Compile và chạy

# e3.c

Compile:

```bash id="b9lhq2"
gcc e3.c -o e3
```

Run:

```bash id="c3m12p"
./e3
```

---

# e4.c

Compile:

```bash id="p3b9vd"
gcc e4.c -o e4
```

Run:

```bash id="t8g31n"
./e4
```

---

# e5.c

Compile:

```bash id="c7t0r0"
gcc e5.c -o e5
```

Run:

```bash id="q7zwrl"
./e5
```

---

# e6.c

Compile:

```bash id="me66zj"
gcc e6.c -o e6
```

Run:

```bash id="d9hz9q"
./e6
```

---

# Tổng kết kiến thức quan trọng

## Pointer và Array liên kết cực chặt

```c id="ycfm2o"
a[i] == *(a + i)
```

---

## Pointer Arithmetic là nền tảng của string manipulation

* di chuyển trong memory
* tính offset
* duyệt array/string

---

## String library trong C dùng pointer rất mạnh

Ví dụ:

* strcpy
* strcat
* strcmp
* strlen

đều hoạt động bằng pointer arithmetic.

---

# Điều quan trọng nhất của Chapter 5

Chapter này bắt đầu cho thấy:

```text id="wb7xx2"
C không thao tác trên object
C thao tác trực tiếp trên memory
```

và pointer chính là công cụ trung tâm của điều đó.

