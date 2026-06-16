# Review Chapter 5 — Command-line Arguments

# 5.10 Command-line Arguments

# Command-line Argument là gì?

Khi chạy chương trình:

```bash id="m1x8q4"
./program hello world 123
```

OS sẽ truyền:

```text id="v7m2q5"
hello
world
123
```

vào chương trình.

---

# main() đặc biệt

C thường viết:

```c id="q4m9x1"
int main(int argc, char *argv[])
```

---

# argc là gì?

```c id="r2x7m5"
argc
```

=

```text id="p8m1q4"
argument count
```

Số lượng argument.

---

# argv là gì?

```c id="y5m2x8"
argv
```

=

```text id="d7q1m4"
argument vector
```

Mảng chứa các string argument.

---

# Ví dụ

Command:

```bash id="n1q8m5"
./program hello world
```

---

# Giá trị

```text id="f4m7x2"
argc = 3
```

---

# argv

```text id="u2m9q1"
argv[0] -> "./program"
argv[1] -> "hello"
argv[2] -> "world"
argv[3] -> NULL
```

---

# argv thực chất là gì?

```c id="x7m1q4"
char *argv[]
```

thực chất tương đương:

```c id="v5m8x2"
char **argv
```

---

# Vì sao?

Vì:

```text id="q2m4x7"
argv là array of char pointers
```

---

# Hình dung memory

```text id="k8m1q5"
argv
------------------------
| ptr | ptr | ptr |
------------------------
   |      |      |
   v      v      v

"./program"
"hello"
"world"
```

---

# Truy cập argument

Ví dụ:

```c id="m7x2q4"
printf("%s\n", argv[1]);
```

Output:

```text id="p5m8x1"
hello
```

---

# Convert string sang số

Command-line luôn là:

```text id="q9m2x5"
string
```

Nên cần:

```c id="d4m7q1"
atoi()
atof()
```

---

# Ví dụ

```c id="v1m8x4"
n = atoi(argv[1]);
```

---

# Pointer Arithmetic với argv

Ví dụ:

```c id="y7m2q5"
while (--argc > 0)
    printf("%s\n", *++argv);
```

---

# Phân tích

## `++argv`

di chuyển sang argument tiếp theo.

---

## `*argv`

lấy string hiện tại.

---

# Đây là phong cách pointer-based rất phổ biến trong C

---

# Ứng dụng thực tế

Command-line argument cực quan trọng trong:

* Linux tool
* compiler
* shell utility
* networking tool
* system programming

---

# Ví dụ nổi tiếng

```bash id="n5x1m8"
gcc main.c -o main
```

Tất cả:

```text id="m2q7x4"
main.c
-o
main
```

đều là command-line arguments.

---

# Ý tưởng Exercise 5-10

# Reverse Polish Expression Calculator

Ví dụ:

```bash id="x8m1q4"
./e10 2 3 4 + *
```

---

# Ý nghĩa

Tính:

```text id="p4m7x1"
2 * (3 + 4)
```

---

# Ý tưởng chính

Duyệt từng argument:

```c id="q7m2x5"
argv++
```

---

# Nếu là số

```c id="f1m8q4"
push(atof(*argv));
```

---

# Nếu là operator

```c id="k5m2x7"
+
-
*
/
```

thì:

```text id="u9m1q4"
pop 2 toán hạng
tính toán
push kết quả
```

---

# Ví dụ stack

Input:

```text id="m4x7q1"
2 3 4 + *
```

---

# Bước 1

```text id="d8m2q5"
push 2
push 3
push 4
```

Stack:

```text id="y1m7x4"
2 3 4
```

---

# Gặp +

```text id="q5m8x2"
4 + 3 = 7
```

Stack:

```text id="f2m9q1"
2 7
```

---

# Gặp *

```text id="x7m4q2"
2 * 7 = 14
```

---

# Ứng dụng lý thuyết

* command-line arguments
* stack
* pointer traversal
* argv arithmetic

---

# Ý tưởng Exercise 5-11

# entab / detab với tab stop argument

Ví dụ:

```bash id="m8q1x4"
./e11 4 8 12 16
```

---

# Ý nghĩa

Tab stop tại:

```text id="q2m7x5"
4
8
12
16
```

---

# Ý tưởng chính

Dùng:

```c id="v5m1q8"
atoi(argv[i])
```

để parse tab stop.

---

# DETAB

```text id="u4m8q2"
\t -> spaces
```

---

# ENTAB

```text id="y7m1x5"
spaces -> \t
```

---

# Ứng dụng lý thuyết

* argv parsing
* pointer array
* string to integer
* command-line utility style

---

# Ý tưởng Exercise 5-12

# Shorthand option

Ví dụ:

```bash id="q8m2x4"
./e12 -4 +5
```

---

# Ý nghĩa

```text id="n1m7q5"
tab stop bắt đầu từ cột 4
mỗi 5 cột tiếp theo
```

---

# Tab stop

```text id="x4m8q1"
4 9 14 19 ...
```

---

# Ý tưởng parse

## argv[1]

```text id="y5m2x8"
-4
```

---

## argv[2]

```text id="d7m1q4"
+5
```

---

# Bỏ dấu

```c id="v2m8x5"
atoi(argv[1] + 1)
```

---

# Vì sao hoạt động?

```text id="k4m7q1"
argv[1] + 1
```

pointer nhảy qua ký tự đầu.

---

# Ví dụ

```text id="u1m9x4"
"-4"
 ^
```

---

```text id="y8m2q5"
argv[1] + 1
```

trỏ tới:

```text id="q5m1x7"
"4"
```

---

# Đây là ứng dụng cực đẹp của pointer arithmetic

---

# Ý tưởng Exercise 5-13

# tail command

Ví dụ:

```bash id="m7q2x4"
./e13 -5
```

---

# Ý nghĩa

In:

```text id="x1m8q5"
5 dòng cuối
```

---

# Ý tưởng chính

## Đọc từng line

```c id="f8m4q1"
getline()
```

---

# Cấp phát động

```c id="q2m7x8"
malloc(strlen(line)+1)
```

---

# Lưu pointer

```c id="v5m1q4"
lineptr[nlines]
```

---

# Sau khi đọc xong

Tính:

```c id="k8m2x5"
start = nlines - n
```

---

# In từ start tới cuối

```c id="y4m7q1"
for (...)
```

---

# Vì sao không dùng array 2 chiều?

Ví dụ:

```c id="u1m8x4"
char lines[1000][1000]
```

rất lãng phí memory.

---

# Pointer Array Approach

```c id="q7m2x5"
char *lineptr[MAXLINES]
```

chỉ cấp đúng số memory cần dùng.

---

# Đây là kỹ thuật chuẩn của Unix utility

---

# Ứng dụng lý thuyết

# 1. Command-line Parsing

```c id="x4m8q2"
argv
argc
```

---

# 2. Pointer Arithmetic

```c id="f1m7x5"
argv + 1
```

---

# 3. Dynamic Memory

```c id="v8m2q4"
malloc
free
```

---

# 4. Pointer Array

```c id="q5m1x8"
char *lineptr[]
```

---

# 5. String Handling

```c id="m2x7q4"
strcpy
strlen
```

---

# Điều quan trọng nhất của section này

Section 5.10 cho thấy:

```text id="u8m1q5"
C được thiết kế để viết command-line utility
```

và:

```text id="y4m7x2"
argv + pointer arithmetic
```

là phong cách cốt lõi của lập trình hệ thống Unix/Linux.

---

# Sau chapter này bạn đã bắt đầu chạm vào:

* Unix philosophy
* system programming style
* memory-oriented programming
* command-line tool architecture

đây chính là tinh thần thật của ngôn ngữ C.

