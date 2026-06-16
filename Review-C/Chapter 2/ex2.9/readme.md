````md
# Exercise 2-9 — Faster `bitcount`

# 2.10 Assignment Operators and Expressions

Trong C, assignment operator dùng để:
- gán giá trị cho biến
- cập nhật dữ liệu
- kết hợp với expression

---

# Basic Assignment

```c
x = 10;
````

Ý nghĩa:

* gán giá trị `10`
* vào biến `x`

---

# Assignment as Expression

Trong C:

```c
x = y = z = 0;
```

hoàn toàn hợp lệ.

Vì:

```c
=
```

cũng là một expression và trả về giá trị vừa gán.

---

# Compound Assignment Operators

| Operator | Equivalent   |              |
| -------- | ------------ | ------------ |
| `+=`     | `x = x + y`  |              |
| `-=`     | `x = x - y`  |              |
| `*=`     | `x = x * y`  |              |
| `/=`     | `x = x / y`  |              |
| `%=`     | `x = x % y`  |              |
| `&=`     | `x = x & y`  |              |
| `        | =`           | `x = x \| y` |
| `^=`     | `x = x ^ y`  |              |
| `>>=`    | `x = x >> y` |              |
| `<<=`    | `x = x << y` |              |

---

# Ví dụ

```c
x += 5;
```

tương đương:

```c
x = x + 5;
```

---

# Bitwise Assignment

Bài này đặc biệt liên quan:

```c
x &= (x - 1);
```

tương đương:

```c
x = x & (x - 1);
```

---

# Vì sao biểu thức này đặc biệt?

Trong hệ:

```text
two's complement
```

khi:

```c
x - 1
```

thì:

* bit `1` ngoài cùng bên phải

  * đổi thành `0`
* các bit `0` phía sau

  * đổi thành `1`

---

# Ví dụ trực quan

```text
x      = 10110000
x - 1  = 10101111
```

AND lại:

```text
10110000
10101111
--------
10100000
```

Bit `1` phải nhất bị xóa.

---

# Ý tưởng bài làm

Bài yêu cầu:

* viết version nhanh hơn của:

```c
bitcount()
```

---

# Version thông thường

Cách cũ:

```c
while (x != 0) {
    if (x & 1)
        ++count;

    x >>= 1;
}
```

Ý tưởng:

* kiểm tra từng bit
* dịch phải liên tục

---

## Nhược điểm

Nếu integer có:

```text
32 bits
```

thì:

* luôn phải duyệt tối đa 32 lần
* kể cả chỉ có 1 bit `1`

---

# Ý tưởng tối ưu

Dùng:

```c
x &= (x - 1);
```

Mỗi lần lặp:

* xóa đúng 1 bit `1`

Ví dụ:

```text
10110100
```

↓

```text
10110000
```

↓

```text
10100000
```

↓

```text
10000000
```

↓

```text
00000000
```

---

# Insight quan trọng

Số lần loop:

* chính là số lượng bit `1`

Không phụ thuộc:

* tổng số bits của integer

---

# Fast Version

```c
while (x != 0) {
    x &= (x - 1);
    ++count;
}
```

---

# Độ hiệu quả

## Version thường

Complexity gần:

```text
O(number of bits)
```

---

## Version tối ưu

Complexity gần:

```text
O(number of set bits)
```

---

# Binary Visualization

Chương trình có thêm:

```c
print_binary()
```

để:

* quan sát bit trực tiếp
* dễ hiểu quá trình xóa bit

---

# Compile

```bash
gcc e9.c -o e9
```

# Run

```bash
./e9
```

---

# Example Output

```text
x in binary:
00000000 00000000 00000000 10110110 

Normal bitcount: 5
Fast bitcount: 5
```

---

# Kết quả đạt được

Chương trình:

* đếm số bit `1`
* minh họa:

  * assignment operator
  * compound assignment
  * bitwise assignment
* áp dụng:

  * `&=`
  * `>>=`
* tối ưu bằng:

```c
x &= (x - 1)
```

để xóa trực tiếp bit `1` ngoài cùng bên phải

```
```

