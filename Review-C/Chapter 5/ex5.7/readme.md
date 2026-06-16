# Review Chapter 5 — Pointer Arrays và Pointers to Pointers

# 5.6 Pointer Arrays; Pointers to Pointers

## Pointer Array là gì?

Pointer array là mảng chứa các pointer.

Ví dụ:

```c id="5m0ov2"
char *lineptr[100];
```

Ý nghĩa:

```text id="a3k0t0"
lineptr là mảng gồm 100 pointer tới char
```

---

## Không phải mảng ký tự

Khác với:

```c id="m6wrz6"
char line[100];
```

là:

```text id="gnnq9t"
100 ký tự liên tiếp trong memory
```

thì:

```c id="xfj9ry"
char *lineptr[100];
```

là:

```text id="30q8yq"
100 địa chỉ memory khác nhau
```

---

# Hình dung memory

Ví dụ:

```c id="8rx86d"
char *lineptr[3];
```

Memory:

```text id="5djlwm"
lineptr[0] -> "Hello"
lineptr[1] -> "World"
lineptr[2] -> "Pointer"
```

---

## Vì sao mạnh?

Cho phép:

* lưu nhiều string có độ dài khác nhau
* không cần mảng 2 chiều cố định
* tiết kiệm memory hơn

---

# String thực chất là char pointer

Ví dụ:

```c id="jlwm2e"
char *s = "Hello";
```

`s` trỏ tới ký tự đầu tiên:

```text id="0m7yd9"
H e l l o \0
^
s
```

---

# Pointer to Pointer

## Cú pháp

```c id="m12v35"
char **p;
```

Ý nghĩa:

```text id="rk1jzi"
p là pointer trỏ tới một char pointer
```

---

# Hình dung

```c id="vg2j3m"
char *s = "Hello";
char **p = &s;
```

Memory:

```text id="6c0k1v"
p -----> s -----> "Hello"
```

---

# Dereference nhiều cấp

```c id="4okh6x"
*p
```

cho:

```text id="6e0oaq"
s
```

---

```c id="l3yd0v"
**p
```

cho:

```text id="kw9b6l"
'H'
```

---

# Đây là nền tảng của:

* command-line arguments
* dynamic string list
* table string
* matrix pointer
* linked data structure

---

# Ứng dụng trong readlines

Trong bài:

```c id="78d4u8"
char *lineptr[MAXLINES];
```

mỗi phần tử:

```text id="fp1rlq"
lineptr[i]
```

trỏ tới một dòng string.

---

# Ý tưởng Exercise 5-7

# Mục tiêu bài toán

Rewrite:

```text id="zb1v8z"
readlines
```

để:

```text id="r3y4mn"
không dùng alloc()
```

mà sử dụng memory do `main()` cấp sẵn.

---

# Phiên bản cũ

Chương trình cũ:

```text id="j1g0pa"
alloc() cấp phát memory động
```

Mỗi dòng:

```text id="cfxy5d"
xin thêm memory
```

---

# Phiên bản mới

Ta tạo sẵn:

```c id="hnl4ux"
char storage[STORAGE];
```

trong `main()`.

---

# Ý tưởng chính

## storage là vùng memory lớn

Ví dụ:

```text id="yftn7s"
storage:
---------------------------------
| Hello | World | Pointer | ...
---------------------------------
```

---

# Pointer p di chuyển trong storage

```c id="b1zwut"
char *p = storage;
```

---

# Sau khi copy một line

```c id="4tqysj"
strcpy(p, line);
```

ta tăng:

```c id="hbd4w6"
p += len + 1;
```

để nhảy sang vùng trống tiếp theo.

---

# lineptr lưu địa chỉ từng dòng

```c id="4izjlwm"
lineptr[nlines++] = p;
```

Nghĩa là:

```text id="6r2g1y"
lineptr[i] trỏ tới đầu dòng thứ i
```

---

# Hình dung hoạt động

## Sau khi nhập:

```text id="53x9br"
Hello
World
Pointer
```

Memory:

```text id="h2r8mi"
storage:
-----------------------------------
|Hello\0World\0Pointer\0
-----------------------------------
```

---

## lineptr

```text id="u3m2h0"
lineptr[0] -> Hello
lineptr[1] -> World
lineptr[2] -> Pointer
```

---

# Đây là kỹ thuật cực quan trọng trong C

Vì:

```text id="w3v9e0"
string list thường được lưu bằng array of pointers
```

---

# Ứng dụng lý thuyết

# 1. Pointer Array

```c id="0mjlwm"
char *lineptr[MAXLINES];
```

Lưu nhiều string bằng địa chỉ.

---

# 2. Address Arithmetic

```c id="6t87zq"
p += len + 1;
```

Di chuyển pointer trong storage.

---

# 3. Character Pointer

```c id="vr4jlwm"
strcpy(p, line);
```

Copy string bằng pointer.

---

# 4. Pointer to Pointer Concept

Khi truyền:

```c id="ejlwm0"
char *lineptr[]
```

thực chất function nhận:

```c id="3lv9s1"
char **lineptr
```

Đây chính là pointer to pointer.

---

# Vì sao cách này nhanh hơn?

## alloc()

Mỗi lần:

```text id="3zjlwm"
malloc/alloc
```

đều có overhead:

* quản lý heap
* bookkeeping
* metadata

---

## storage cố định

Ta chỉ:

```text id="2jlwmx"
di chuyển pointer
```

không cần cấp phát động.

---

# Kết quả

Phiên bản mới:

* đơn giản hơn
* ít overhead hơn
* nhanh hơn
* locality memory tốt hơn

---

# Nhưng có trade-off

## storage cố định

Ví dụ:

```c id="jlwm88"
#define STORAGE 10000
```

Nếu nhập quá nhiều:

```text id="jlwm77"
hết memory
```

---

# Tổng kết kiến thức quan trọng

## Pointer array

```c id="jlwm66"
char *arr[]
```

là kỹ thuật chuẩn để quản lý string list.

---

## Pointer to pointer

```c id="jlwm55"
char **p
```

là nền tảng của:

* argv
* dynamic strings
* table data
* linked structure

---

## Address arithmetic giúp thao tác memory trực tiếp

```c id="jlwm44"
p += len
```

---

# Điều quan trọng nhất của section này

Chapter 5 bắt đầu chuyển từ:

```text id="jlwm33"
"biến"
```

sang:

```text id="jlwm22"
"quản lý memory bằng địa chỉ"
```

và đó chính là bản chất thật của lập trình C.

