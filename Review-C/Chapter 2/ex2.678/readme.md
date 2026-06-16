````md id="j2m6i9"
# Exercise 2-6 / 2-7 / 2-8 — Bitwise Operations

# 2.9 Bitwise Operators

Bitwise operators thao tác trực tiếp trên từng bit của dữ liệu integer.

Ví dụ:

```text id="bq2kqz"
5  = 0101
12 = 1100
````

---

# AND `&`

```c id="q0s71e"
x & y
```

Bit chỉ là `1` khi:

* cả 2 bit đều là `1`

Ví dụ:

```text id="0xowis"
0101
1100
----
0100
```

---

# OR `|`

```c id="g4wuhs"
x | y
```

Bit là `1` nếu:

* ít nhất một bit là `1`

Ví dụ:

```text id="stbyc2"
0101
1100
----
1101
```

---

# XOR `^`

```c id="fyf2if"
x ^ y
```

Bit là `1` nếu:

* hai bit khác nhau

Ví dụ:

```text id="j0fgnv"
0101
1100
----
1001
```

---

## XOR Reminder

Rất hay dùng để:

* invert bit
* toggle flag

Vì:

```text id="7dph8z"
1 ^ 1 = 0
0 ^ 1 = 1
```

---

# NOT `~`

```c id="b6jv5s"
~x
```

Đảo toàn bộ bit.

Ví dụ:

```text id="zhk8e2"
00001111
```

→

```text id="5c5mw5"
11110000
```

---

# Left Shift `<<`

```c id="x9ut6f"
x << n
```

Dịch bit sang trái `n` vị trí.

Ví dụ:

```text id="0y1w7e"
00000101 << 1
```

→

```text id="6n1sqz"
00001010
```

Tương đương:

```text id="3sdrp7"
x * 2^n
```

---

# Right Shift `>>`

```c id="rx8t9w"
x >> n
```

Dịch bit sang phải `n` vị trí.

Ví dụ:

```text id="zjlwmj"
00001010 >> 1
```

→

```text id="1f5z4v"
00000101
```

Tương đương gần giống:

```text id="8r14ho"
x / 2^n
```

---

# Masking

Bitwise thường dùng với:

```text id="fkg4m2"
mask
```

để:

* lấy bit
* set bit
* clear bit
* invert bit

Ví dụ mask:

```text id="z0gw9o"
00000111
```

dùng để lấy:

* 3 bit cuối

---

# Ý tưởng bài 2-6 — `setbits(x,p,n,y)`

Mục tiêu:

* lấy `n` bit phải nhất của `y`
* ghi vào `x`
* tại vị trí bắt đầu từ `p`

Các bit khác:

* giữ nguyên

---

## Bước 1 — Tạo mask

```c id="tjlwmu"
mask = ~(~0 << n)
```

Ví dụ:

```text id="v90u8u"
n = 3
```

→

```text id="h7dgim"
00000111
```

---

## Bước 2 — Xóa vùng bit cũ trong `x`

```c id="1kl9eh"
x & ~(mask << shift)
```

Ý nghĩa:

* clear vùng cần ghi

---

## Bước 3 — Chèn bit từ `y`

```c id="8yqibw"
(y & mask) << shift
```

Sau đó OR vào `x`.

---

# Ý tưởng bài 2-7 — `invert(x,p,n)`

Mục tiêu:

* đảo:

  * `1 -> 0`
  * `0 -> 1`

trong vùng `n bits`.

---

## Cách thực hiện

Tạo mask:

```c id="mjlwm5"
00011100
```

sau đó dùng:

```c id="8i2w26"
x ^ mask
```

---

## Vì sao XOR đảo bit được?

```text id="6iy8hb"
1 ^ 1 = 0
0 ^ 1 = 1
```

Nên:

* bit nào AND với `1`
* sẽ bị đảo trạng thái

---

# Ý tưởng bài 2-8 — `rightrot(x,n)`

Mục tiêu:

* xoay bit sang phải
* bit rơi ra bên phải:

  * quay lại bên trái

---

## Ví dụ

```text id="u7ghlt"
10110011
```

xoay phải 3 bit:

```text id="v8n4t0"
01110110
```

---

# Cách thực hiện

## Bước 1 — Dịch phải

```c id="fjlwmf"
x >> n
```

---

## Bước 2 — Lấy bit bị rơi

```c id="63dx6y"
x << (bits - n)
```

---

## Bước 3 — Ghép lại bằng OR

```c id="w9c0li"
(right part) | (wrapped part)
```

---

# Binary Visualization Helper

Chương trình có thêm:

```c id="mncy6n"
print_binary()
```

để:

* hiển thị bit trực quan
* dễ debug
* dễ quan sát kết quả

---

# Compile

```bash id="nq4n0p"
gcc e678.c -o e678
```

# Run

```bash id="owp5qn"
./e678
```

---

# Example Output

```text id="nnfuwj"
Original x:
00000000 00000000 00000000 10110110 

Original y:
00000000 00000000 00000000 00011101 

=== setbits(x, 5, 3, y) ===
00000000 00000000 00000000 10111110 

=== invert(x, 5, 3) ===
00000000 00000000 00000000 10001010 

=== rightrot(x, 3) ===
11000000 00000000 00000000 00010110
```

---

# Kết quả đạt được

Chương trình:

* thao tác bit trực tiếp bằng:

  * AND
  * OR
  * XOR
  * NOT
  * shift operators
* thực hiện:

  * set bit
  * invert bit
  * rotate bit
* minh họa rõ:

  * masking
  * bit extraction
  * bit insertion
  * bit rotation

```
```

