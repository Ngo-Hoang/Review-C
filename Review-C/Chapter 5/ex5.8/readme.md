# Review Chapter 5 — Initialization of Pointer Arrays

# 5.8 Initialization of Pointer Arrays

## Pointer Array là gì?

Pointer array là mảng chứa các pointer.

Ví dụ:

```c id="f2n7q1"
char *name[3];
```

Ý nghĩa:

```text id="9v2y5x"
name là mảng gồm 3 pointer tới char
```

---

# Khởi tạo Pointer Array

Ví dụ:

```c id="v7m1c8"
char *month_name[] = {
    "Illegal month",
    "January",
    "February",
    "March"
};
```

---

# Điều gì thực sự xảy ra?

Compiler tạo:

## Các string literal

```text id="m8r2c0"
"January"
"February"
"March"
```

ở vùng memory riêng.

---

## Sau đó

```c id="n4w6k2"
month_name[0]
```

trỏ tới:

```text id="d5j1x9"
"Illegal month"
```

---

```c id="b3u8r7"
month_name[1]
```

trỏ tới:

```text id="q2t0v4"
"January"
```

---

# Hình dung memory

```text id="h1f6e8"
month_name
---------------------------------
| ptr | ptr | ptr | ptr |
---------------------------------
   |      |      |      |
   v      v      v      v

"Illegal month"
"January"
"February"
"March"
```

---

# Đây KHÔNG phải mảng 2 chiều

Khác với:

```c id="w7n4r0"
char month_name[][15]
```

Pointer array:

```c id="x5q9z2"
char *month_name[]
```

linh hoạt hơn vì:

* string có thể dài ngắn khác nhau
* không cần fixed-size
* tiết kiệm memory

---

# Vì sao thường dùng?

Pointer array cực phổ biến trong:

* command table
* keyword table
* month/day name
* dictionary
* error message table

---

# Ví dụ thực tế

```c id="r8m3y1"
char *keyword[] = {
    "if",
    "else",
    "while",
    "return"
};
```

---

# Truy cập

```c id="k6c4v7"
printf("%s\n", keyword[0]);
```

Output:

```text id="p0x7s5"
if
```

---

# Pointer Array và Pointer to Pointer

Ví dụ:

```c id="g2j9u6"
char *month_name[];
```

Tên mảng:

```c id="c8n5w1"
month_name
```

thực chất là:

```text id="l7t2q4"
pointer tới phần tử đầu tiên
```

Nên có thể xem như:

```c id="e1r4m8"
char **
```

---

# Đây là lý do argv hoạt động

```c id="a9f2z6"
int main(int argc, char *argv[])
```

thực chất:

```c id="y4d7c1"
argv là array of char pointers
```

---

# Ứng dụng trong day_of_year

Trong bài e8:

```c id="m1x8r3"
static char daytab[2][13]
```

---

# Ý nghĩa

Ta có:

```text id="z5q0u2"
2 hàng:
- non-leap year
- leap year
```

và:

```text id="p3j7w9"
13 cột:
- month 0 -> 12
```

---

# Hình dung

```text id="k1n6v5"
daytab[0][2] = 28
daytab[1][2] = 29
```

---

# Đây là bảng tra cứu (lookup table)

Thay vì:

```text id="v6r2m8"
if else rất dài
```

ta chỉ cần:

```c id="h4c9x0"
daytab[leap][month]
```

---

# Ý tưởng Exercise 5-8

# Mục tiêu bài toán

Fix lỗi:

```text id="u7p5y1"
không có error checking
```

trong:

* `day_of_year`
* `month_day`

---

# Vấn đề phiên bản cũ

Ví dụ:

```c id="n2w4f7"
day_of_year(2023, 20, 50)
```

vẫn truy cập:

```c id="b8r1x3"
daytab[...][20]
```

Điều này nguy hiểm vì:

```text id="d9m6q4"
out-of-bounds memory access
```

---

# Ý tưởng xử lý

# 1. Kiểm tra month hợp lệ

```c id="t4k8n2"
if (month < 1 || month > 12)
    return -1;
```

---

# 2. Kiểm tra day hợp lệ

```c id="y5m7r9"
if (day < 1 || day > daytab[leap][month])
    return -1;
```

---

# Ứng dụng lookup table

```c id="g6n2v8"
daytab[leap][month]
```

cho biết số ngày tối đa của tháng.

Ví dụ:

```text id="x8p1w4"
February:
- leap year -> 29
- non-leap -> 28
```

---

# month_day()

## Ý tưởng

Đổi:

```text id="h9k3r7"
day thứ bao nhiêu trong năm
```

thành:

```text id="q1m5t8"
month + day
```

---

# Ví dụ

```text id="v2r8n6"
yearday = 60
```

Trong năm nhuận:

```text id="k7w4m1"
-> February 29
```

---

# Cách hoạt động

Ta liên tục trừ:

```c id="n6x9p2"
yearday -= daytab[leap][i];
```

cho tới khi:

```text id="d1t7k5"
yearday <= số ngày của tháng hiện tại
```

---

# Error Checking

## Kiểm tra yearday

```c id="w8m2q4"
365 hoặc 366 tùy leap year
```

---

# Ví dụ

```c id="j3r6v9"
month_day(2023, 400, ...)
```

→ invalid.

---

# Ứng dụng lý thuyết

# 1. Lookup Table

```c id="c4k8w7"
daytab[2][13]
```

Giúp truy cập dữ liệu cực nhanh.

---

# 2. Array Indexing

```c id="v5m9x1"
daytab[leap][month]
```

---

# 3. Pointer/Array Relationship

Trong function parameter:

```c id="f7n1r3"
int *pmonth
int *pday
```

Cho phép function trả nhiều giá trị.

---

# 4. Table-driven Programming

Thay vì:

```text id="u8p4n6"
if else lớn
```

ta dùng:

```text id="q2x7m9"
data table
```

Đây là phong cách rất phổ biến trong C system programming.

---

# Điều quan trọng nhất của section này

Section này cho thấy:

```text id="e6v1k4"
C thường giải quyết bài toán bằng memory table
```

thay vì:

```text id="g9w5r2"
logic phức tạp
```

và pointer array là công cụ cực mạnh để làm điều đó.

