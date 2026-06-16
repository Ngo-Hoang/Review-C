````md id="tr6f83"
# Exercise 2-3 — Hexadecimal String to Integer (`htoi`)

# 2.7 Type Conversions

Trong C, dữ liệu có thể được chuyển đổi giữa các kiểu khác nhau.

Có 2 dạng:
- implicit conversion (tự động)
- explicit conversion (ép kiểu bằng cast)

---

# Implicit Conversion

C tự động chuyển kiểu khi biểu thức chứa nhiều kiểu dữ liệu khác nhau.

Ví dụ:

```c
int x = 10;
float y = 3.5;

float z = x + y;
````

Ở đây:

```c
x
```

được tự động chuyển:

```c
int -> float
```

trước khi cộng.

---

# Integer Promotion

Các kiểu nhỏ hơn `int` thường được nâng cấp thành `int`.

Ví dụ:

```c
char c = 'A';
int x = c;
```

Thực tế:

```c
'A' -> 65
```

theo ASCII.

---

# Explicit Conversion (Casting)

Dùng:

```c
(type)
```

Ví dụ:

```c
float x = 5.7;

int y = (int)x;
```

Kết quả:

```text
y = 5
```

phần thập phân bị cắt bỏ.

---

# Automatic Conversion in Expressions

Ví dụ:

```c
5 / 2
```

Kết quả:

```text
2
```

vì:

* cả 2 là integer
* phép chia integer

---

Nếu:

```c
5.0 / 2
```

hoặc:

```c
(float)5 / 2
```

thì:

```text
2.5
```

---

# Type Conversion trong bài `htoi`

Bài này tận dụng conversion giữa:

* ký tự (`char`)
* giá trị ASCII (`int`)

Ví dụ:

```c
'0' -> 48
'9' -> 57
'A' -> 65
'a' -> 97
```

---

# Chuyển ký tự sang số

Ví dụ:

```c
digit = s[i] - '0';
```

Nếu:

```c
s[i] = '7'
```

thì:

```text
55 - 48 = 7
```

---

# Chuyển Hex Character

Ví dụ:

```c
digit = s[i] - 'A' + 10;
```

Nếu:

```c
s[i] = 'F'
```

thì:

```text
70 - 65 + 10 = 15
```

---

# Ý tưởng thực hiện

Chương trình thực hiện:

1. Nhận chuỗi hexadecimal từ người dùng
2. Bỏ qua:

```text
0x
0X
```

nếu có
3. Duyệt từng ký tự
4. Chuyển:

* `0-9`
* `a-f`
* `A-F`

thành giá trị decimal tương ứng
5. Cộng dồn theo base 16

---

# Công thức chính

```c
result = result * 16 + digit;
```

Tương tự:

```text
123

= ((1 * 10) + 2) * 10 + 3
```

Hexadecimal:

```text
1A3F

= (((1 * 16) + 10) * 16 + 3) * 16 + 15
```

---

# Compile

```bash
gcc e3.c -o e3
```

# Run

```bash
./e3
```

---

# Example Output

Input:

```text
0x1A3F
```

Output:

```text
Enter hexadecimal number: 0x1A3F
Decimal value: 6719
```

---

# Example khác

Input:

```text
FF
```

Output:

```text
Enter hexadecimal number: FF
Decimal value: 255
```

---

# Kết quả đạt được

Chương trình:

* xử lý hexadecimal string
* hỗ trợ:

  * `0x`
  * `0X`
  * chữ thường
  * chữ hoa
* chuyển đổi đúng sang decimal
* áp dụng:

  * type conversion
  * ASCII arithmetic
  * base-16 accumulation

```
```

