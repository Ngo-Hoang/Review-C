````md
# Exercise 2-2 — Loop Without `&&` and `||`

## 2.3 Constants

Constant là giá trị không thay đổi trong quá trình chạy chương trình.

### Integer Constants

```c
10
100
-5
````

### Floating-point Constants

```c
3.14
0.5
1e-3
```

### Character Constants

```c
'a'
'\n'
'\0'
```

* `'a'` thực chất là giá trị ASCII
* `'\0'` dùng để kết thúc chuỗi trong C

---

## String Constants

```c
"hello"
"world"
```

Chuỗi trong C luôn tự động thêm:

```c
'\0'
```

ở cuối chuỗi.

---

## Symbolic Constants

Dùng:

```c
#define MAXLINE 1000
```

Giúp:

* tránh hard-code
* dễ bảo trì
* tăng khả năng đọc code

---

# 2.4 Declarations

Biến cần được khai báo trước khi sử dụng.

Ví dụ:

```c
int i;
char c;
float x;
```

Có thể vừa khai báo vừa khởi tạo:

```c
int count = 0;
```

---

## Scope Reminder

Biến khai báo trong block:

```c
{
    int x;
}
```

chỉ tồn tại trong block đó.

---

# 2.5 Arithmetic Operators

| Operator | Meaning     |
| -------- | ----------- |
| `+`      | cộng        |
| `-`      | trừ         |
| `*`      | nhân        |
| `/`      | chia        |
| `%`      | chia lấy dư |

Ví dụ:

```c
a + b
x * y
n % 2
```

---

## Increment / Decrement

```c
++i
i++
--i
i--
```

### Reminder

* `++i` → tăng trước rồi dùng
* `i++` → dùng trước rồi tăng

---

# 2.6 Relational and Logical Operators

## Relational Operators

| Operator | Meaning           |
| -------- | ----------------- |
| `>`      | lớn hơn           |
| `<`      | nhỏ hơn           |
| `>=`     | lớn hơn hoặc bằng |
| `<=`     | nhỏ hơn hoặc bằng |
| `==`     | bằng              |
| `!=`     | khác              |

Kết quả:

* `0` → false
* khác `0` → true

Ví dụ:

```c
i < 10
c == '\n'
```

---

# Logical Operators

| Operator | Meaning |   |    |
| -------- | ------- | - | -- |
| `&&`     | AND     |   |    |
| `        |         | ` | OR |
| `!`      | NOT     |   |    |

Ví dụ:

```c
i < lim-1 && c != EOF
```

---

## Short-circuit Evaluation (Quan trọng)

Toán tử logic trong C có cơ chế **short-circuit**.

### Với `&&`

Nếu vế trái là false:

```c
a && b
```

thì:

* vế phải sẽ KHÔNG được kiểm tra
* vì kết quả chắc chắn false

Ví dụ:

```c
i < lim && getchar() != EOF
```

Nếu:

```c
i < lim
```

đã false thì:

```c
getchar()
```

không chạy nữa.

---

### Với `||`

Nếu vế trái là true:

```c
a || b
```

thì:

* vế phải sẽ KHÔNG được kiểm tra
* vì kết quả chắc chắn true

---

## Ý nghĩa thực tế

Short-circuit giúp:

* tăng hiệu năng
* tránh phép tính không cần thiết
* tránh lỗi runtime

Ví dụ tránh chia cho 0:

```c
x != 0 && y / x > 10
```

Nếu:

```c
x != 0
```

false thì:

```c
y / x
```

không bị thực hiện.

---

# Ý tưởng bài làm

Bài tập yêu cầu viết lại:

```c
for(i = 0; i < lim-1 && (c=getchar()) != EOF && c != '\n'; ++i)
```

nhưng:

* không dùng `&&`
* không dùng `||`

---

# Cách thực hiện

Thay vì gom nhiều điều kiện trong `for`, chương trình:

* dùng `while(1)`
* kiểm tra từng điều kiện bằng `if`
* nếu sai thì `break`

Ví dụ:

```c
if (i >= MAXLINE - 1)
    break;
```

---

## Logic tương đương

Các điều kiện được kiểm tra tuần tự:

1. buffer còn chỗ không
2. có gặp EOF không
3. có gặp newline không

Nếu bất kỳ điều kiện nào sai:

* thoát loop ngay

Cách này mô phỏng gần giống cơ chế short-circuit của `&&`.

---

# Compile

```bash
gcc e2.c -o e2
```

# Run

```bash
./e2
```

---

# Example Output

Input:

```text
hello world
```

Output:

```text
Input string: hello world
```

---

# Kết quả đạt được

Chương trình:

* đọc chuỗi từ bàn phím
* dừng khi:

  * gặp EOF
  * gặp newline
  * đầy buffer
* không sử dụng:

  * `&&`
  * `||`
* vẫn giữ nguyên logic vòng lặp gốc
* mô phỏng được cơ chế kiểm tra tuần tự giống short-circuit

```
```

