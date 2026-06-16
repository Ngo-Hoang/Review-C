# Review Chapter 5 — Pointer và Function Arguments

## 5.1 Pointers and Addresses

### Pointer là gì?

Pointer là biến dùng để lưu địa chỉ bộ nhớ của một biến khác.

Ví dụ:

```c
int x = 10;
int *p = &x;
```

* `x` là biến kiểu `int`
* `&x` lấy địa chỉ của `x`
* `p` là pointer tới `int`
* `p` lưu địa chỉ của `x`

---

## Hai toán tử quan trọng

### Toán tử `&` — Address Of

Dùng để lấy địa chỉ biến.

```c
int x = 5;
printf("%p", &x);
```

---

### Toán tử `*` — Dereference

Dùng để truy cập giá trị tại địa chỉ mà pointer đang trỏ tới.

```c
int x = 5;
int *p = &x;

printf("%d", *p);
```

Kết quả:

```text
5
```

---

## Mối quan hệ giữa biến và pointer

Ví dụ:

```c
int x = 100;
int *p = &x;
```

| Thành phần | Giá trị       |
| ---------- | ------------- |
| `x`        | 100           |
| `&x`       | địa chỉ của x |
| `p`        | địa chỉ của x |
| `*p`       | 100           |

---

## Pointer thay đổi trực tiếp dữ liệu

```c
int x = 10;
int *p = &x;

*p = 50;
```

Lúc này:

```text
x = 50
```

Vì `*p` truy cập trực tiếp vùng nhớ của `x`.

---

## Kiểu dữ liệu của pointer

Pointer phải đúng kiểu dữ liệu mà nó trỏ tới.

```c
int *p;
char *c;
float *f;
```

Điều này giúp compiler biết cần đọc bao nhiêu byte từ bộ nhớ.

---

## NULL Pointer

Pointer chưa trỏ tới đâu nên gán NULL.

```c
int *p = NULL;
```

Tránh truy cập pointer rác gây crash chương trình.

---

# 5.2 Pointers and Function Arguments

## Truyền tham trị (Pass by Value)

Trong C, mặc định hàm nhận bản sao dữ liệu.

Ví dụ:

```c
void test(int x)
{
    x = 100;
}
```

```c
int a = 5;
test(a);
```

Sau khi gọi:

```text
a vẫn bằng 5
```

Vì `x` chỉ là bản sao.

---

## Muốn sửa biến thật → dùng pointer

Ví dụ:

```c
void swap(int *a, int *b)
{
    int temp;

    temp = *a;
    *a = *b;
    *b = temp;
}
```

Gọi:

```c
int x = 10;
int y = 20;

swap(&x, &y);
```

Kết quả:

```text
x = 20
y = 10
```

---

## Ý tưởng cốt lõi

Thay vì truyền giá trị:

```c
swap(x, y);
```

ta truyền địa chỉ:

```c
swap(&x, &y);
```

Khi đó hàm thao tác trực tiếp lên dữ liệu thật trong memory.

---

# Ý tưởng thực hiện Exercise 5-1 và 5-2

## Exercise 5-1 — Fix `getint`

### Vấn đề

Phiên bản gốc xem:

```text
+
-
```

là số hợp lệ và trả về `0`.

Điều này sai vì dấu `+` hoặc `-` phải đi kèm digit phía sau.

---

## Cách xử lý

Sau khi đọc `+` hoặc `-`:

1. Đọc tiếp ký tự kế tiếp
2. Kiểm tra có phải digit không
3. Nếu không:

   * trả lại ký tự vừa đọc bằng `ungetch`
   * trả lại luôn dấu `+` hoặc `-`
   * return `0`

---

## Ý nghĩa

Giúp stream input không bị mất dữ liệu.

Ví dụ:

```text
+abc
```

sẽ không ăn mất ký tự `+`.

---

# Exercise 5-2 — Write `getfloat`

## Ý tưởng

`getfloat` gần giống `getint` nhưng cần:

1. Đọc phần nguyên
2. Đọc dấu `.`
3. Đọc phần thập phân
4. Chia theo lũy thừa 10

---

## Ví dụ

Input:

```text
12.34
```

Quá trình:

```text
12      -> phần nguyên
34      -> phần thập phân
power = 100
```

Kết quả:

```text
12.34
```

---

## Công thức

```c
value = value / power;
```

Ví dụ:

```text
1234 / 100 = 12.34
```

---

# Kiến thức pointer xuất hiện trong bài

## `getint(int *pn)`

```c
*pn = value;
```

Hàm sửa trực tiếp biến bên ngoài thông qua pointer.

---

## `getfloat(float *pf)`

```c
*pf = value;
```

Tương tự nhưng với kiểu `float`.

---

# Compile và chạy

Tên file:

```text
e12.c
```

Compile:

```bash
gcc e12.c -o e12
```

Chạy:

```bash
./e12
```

---

# Ví dụ chạy

```text
=== Test getint ===
Nhap integer: -123
Integer = -123

=== Test getfloat ===
Nhap float: 45.67
Float = 45.670000
```

---

# Tổng kết

## Pointer giúp:

* thao tác trực tiếp memory
* truyền dữ liệu hiệu quả
* cho phép function thay đổi biến bên ngoài

---

## Hai bài exercise tập trung vào:

* sử dụng pointer làm function argument
* xử lý input stream
* push back character bằng `ungetch`
* parsing integer và floating-point number
* hiểu rõ cách hoạt động của dereference `*`

