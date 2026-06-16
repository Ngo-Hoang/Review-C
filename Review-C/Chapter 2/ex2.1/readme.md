````md
# Exercise 2-1 — Variable Names & Data Types and Sizes

## 2.1 Variable Names
Tên biến (`identifier`) dùng để định danh biến, hàm hoặc đối tượng trong chương trình C.

### Quy tắc nhanh
- Chỉ gồm:
  - chữ cái
  - số
  - dấu `_`
- Không bắt đầu bằng số
- Phân biệt hoa thường
- Không được trùng keyword của C

Ví dụ:

```c
packet_count
buffer_size
rx_pkt_len
````

---

## 2.2 Data Types and Sizes

### Integer Types

| Type  | Typical Size |
| ----- | ------------ |
| char  | 1 byte       |
| short | 2 bytes      |
| int   | 4 bytes      |
| long  | 8 bytes      |

---

## Signed vs Unsigned

### Signed

Có thể lưu:

* số âm
* số dương

Với `n bits`:

Min:

```text
-(2^(n-1))
```

Max:

```text
2^(n-1) - 1
```

Ví dụ `int 32-bit`:

```text
Min = -2^31
Max =  2^31 - 1
```

---

### Unsigned

Chỉ lưu số dương.

Công thức:

```text
0 -> 2^n - 1
```

Ví dụ `unsigned int 32-bit`:

```text
0 -> 4294967295
```

---

## Bit Shift Reminder

Phép dịch trái:

```c
1 << n
```

tương đương:

```text
2^n
```

Ví dụ:

```c
1 << 3
```

=

```text
2^3 = 8
```

Do đó chương trình dùng:

```c
(1ULL << bits) - 1
```

để tính:

```text
2^n - 1
```

---

## Floating-point Types

| Type        | Typical Size |
| ----------- | ------------ |
| float       | 4 bytes      |
| double      | 8 bytes      |
| long double | 16 bytes     |

Dùng để lưu số thực theo chuẩn IEEE754.

---

# Ý tưởng thực hiện

Chương trình gồm 2 phần:

## 1. In giá trị từ thư viện chuẩn

Sử dụng:

```c
limits.h
float.h
```

để lấy:

* min/max của integer
* giới hạn floating-point

---

## 2. Tự tính bằng bit shifting

Dựa trên:

```text
1 << n = 2^n
```

Kết hợp:

```text
signed:
-(2^(n-1)) -> 2^(n-1)-1

unsigned:
0 -> 2^n - 1
```

Sau đó:

* lấy số bits bằng `sizeof(type) * 8`
* tính min/max
* in kết quả

---

# Compile

```bash
gcc e1.c -o e1
```

# Run

```bash
./e1
```

---

# Example Output

```text
===== VALUES FROM STANDARD HEADERS =====

char:
  CHAR_MIN = -128
  CHAR_MAX = 127
  UCHAR_MAX = 255

short:
  SHRT_MIN = -32768
  SHRT_MAX = 32767
  USHRT_MAX = 65535

int:
  INT_MIN = -2147483648
  INT_MAX = 2147483647
  UINT_MAX = 4294967295

long:
  LONG_MIN = -9223372036854775808
  LONG_MAX = 9223372036854775807
  ULONG_MAX = 18446744073709551615

===== DIRECT COMPUTATION =====

char (8 bits):
  signed min = -128
  signed max = 127
  unsigned max = 255

short (16 bits):
  signed min = -32768
  signed max = 32767
  unsigned max = 65535

int (32 bits):
  signed min = -2147483648
  signed max = 2147483647
  unsigned max = 4294967295

long (64 bits):
  signed min = -9223372036854775808
  signed max = 9223372036854775807
  unsigned max = 0

===== FLOATING-POINT RANGES =====

float:
  min = 1.175494e-38
  max = 3.402823e+38

double:
  min = 2.225074e-308
  max = 1.797693e+308

long double:
  min = 3.362103e-4932
  max = 1.189731e+4932
```

```
```

