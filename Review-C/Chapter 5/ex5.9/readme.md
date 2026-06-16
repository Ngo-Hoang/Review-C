# Review Chapter 5 — Pointers vs. Multi-dimensional Arrays

# 5.9 Pointers vs. Multi-dimensional Arrays

# Multi-dimensional Array là gì?

Ví dụ:

```c id="q2m8v1"
int a[3][4];
```

Ý nghĩa:

```text id="y7p4n2"
3 hàng, 4 cột
```

---

# Hình dung memory

```text id="d4k1r7"
a[0][0] a[0][1] a[0][2] a[0][3]
a[1][0] a[1][1] a[1][2] a[1][3]
a[2][0] a[2][1] a[2][2] a[2][3]
```

Memory thực tế:

```text id="v3m7q8"
liên tiếp trên RAM
```

---

# Tên mảng là pointer

Ví dụ:

```c id="p8t2x5"
a
```

thực chất là:

```text id="f5r9k1"
pointer tới hàng đầu tiên
```

---

# a[i] là gì?

```c id="u6w4n3"
a[i]
```

là:

```text id="b1q7m9"
pointer tới hàng thứ i
```

---

# a[i][j]

Thực chất:

```c id="m2x5r8"
*(*(a + i) + j)
```

---

# Phân tích

## `(a + i)`

Di chuyển tới hàng thứ i.

---

## `*(a + i)`

Lấy pointer của hàng đó.

---

## `*(a + i) + j`

Di chuyển tới cột thứ j.

---

## `*(*(a + i) + j)`

Lấy giá trị cuối cùng.

---

# Đây là điều cực quan trọng

Array indexing trong C:

```c id="x8n2p4"
a[i][j]
```

thực chất chỉ là:

```text id="c5r7k1"
pointer arithmetic + dereference
```

---

# Multi-dimensional Array và Pointer khác nhau thế nào?

# Ví dụ 1

```c id="w3q9t6"
int a[3][4];
```

Memory:

```text id="v2m4k7"
liên tiếp hoàn toàn
```

---

# Ví dụ 2

```c id="n7x1r5"
int *p[3];
```

Đây là:

```text id="b8q4m2"
array of pointers
```

Không đảm bảo memory liên tiếp.

---

# So sánh

| Multi-dimensional Array | Array of Pointers     |
| ----------------------- | --------------------- |
| memory liên tiếp        | memory có thể rời rạc |
| fixed-size              | linh hoạt hơn         |
| nhanh cache             | linh động dữ liệu     |
| compiler biết layout    | tự quản lý pointer    |

---

# Ví dụ cực quan trọng

```c id="u5m8r3"
char daytab[2][13]
```

---

# Ý nghĩa

```text id="d7p2x6"
2 hàng:
- non-leap
- leap
```

```text id="h4q9k1"
13 cột:
- month 0 -> 12
```

---

# daytab thực chất hoạt động như pointer

Ví dụ:

```c id="t6w1m8"
*(daytab + 1)
```

→ hàng leap year.

---

```c id="p2r8x4"
*(*(daytab + 1) + 2)
```

→ số ngày tháng 2 của leap year.

---

# Đây chính là nền tảng của Exercise 5-9

---

# Ý tưởng Exercise 5-9

# Mục tiêu

Rewrite:

* `day_of_year`
* `month_day`

sử dụng:

```text id="k9m4q2"
pointer thay cho array indexing
```

---

# Phiên bản cũ

```c id="r1x7m5"
daytab[leap][month]
```

---

# Phiên bản pointer

```c id="v4p8n1"
*(*(daytab + leap) + month)
```

hoặc:

```c id="z6m2r9"
p = *(daytab + leap);
*(p + month)
```

---

# Ý tưởng chính

# 1. Chọn đúng hàng

```c id="j5q7x3"
p = *(daytab + leap);
```

---

# Phân tích

## `daytab`

pointer tới hàng đầu tiên.

---

## `daytab + leap`

di chuyển:

```text id="y1m4p8"
0 -> non-leap
1 -> leap
```

---

## `*(daytab + leap)`

lấy pointer tới row đó.

---

# Ví dụ

Nếu:

```c id="f8r2m6"
leap = 1
```

thì:

```c id="a3q9w7"
p = daytab[1]
```

---

# 2. Truy cập tháng bằng pointer arithmetic

```c id="n4x1m8"
*(p + month)
```

---

# Tương đương

```c id="q7m5r2"
daytab[leap][month]
```

---

# 3. Duyệt bảng bằng pointer

Trong:

```c id="h2p8x4"
for (i = 1; i < month; i++)
    day += *(p + i);
```

---

# Ý nghĩa

Ta cộng số ngày của từng tháng trước đó.

---

# month_day()

## Ý tưởng

Liên tục trừ:

```c id="r9m2x6"
yearday -= *(p + i);
```

để tìm tháng tương ứng.

---

# Đây là ứng dụng trực tiếp của:

* pointer arithmetic
* dereference
* row pointer

---

# Vì sao bài này quan trọng?

Exercise này giúp hiểu:

```text id="k4q7m1"
multi-dimensional array thực chất hoạt động bằng pointer
```

---

# Điều compiler thực sự làm

Ví dụ:

```c id="w1m8r5"
daytab[1][2]
```

compiler biến thành:

```c id="c6x2p9"
*(*(daytab + 1) + 2)
```

---

# Đây là bản chất thật của indexing trong C

---

# Ứng dụng lý thuyết

# 1. Pointer to Array Row

```c id="u8q3m6"
p = *(daytab + leap);
```

---

# 2. Address Arithmetic

```c id="b5r1x7"
p + month
```

---

# 3. Dereference

```c id="y2m9q4"
*(p + month)
```

---

# 4. Multi-dimensional Array Layout

Compiler tự tính:

```text id="f7x4m2"
offset memory
```

để truy cập phần tử.

---

# Điều quan trọng nhất của section này

Section 5.9 cho thấy:

```text id="z1q8m5"
array indexing chỉ là syntax sugar
```

bên dưới:

```text id="n6r2x9"
mọi thứ đều là pointer arithmetic
```

và đó chính là lý do C cực mạnh trong:

* system programming
* kernel
* embedded
* networking
* memory manipulation

