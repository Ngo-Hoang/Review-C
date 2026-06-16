````md
# Exercise 2-10 — Rewrite `lower()` Using Conditional Expression

# 2.11 Conditional Expressions

C cung cấp:
```c
? :
````

được gọi là:

```text
conditional expression
```

hoặc:

```text
ternary operator
```

---

# Cú pháp

```c
condition ? expr1 : expr2
```

Ý nghĩa:

* nếu condition đúng:

  * trả về `expr1`
* ngược lại:

  * trả về `expr2`

---

# Tương đương với if-else

Ví dụ:

```c
if (a > b)
    max = a;
else
    max = b;
```

có thể viết:

```c
max = (a > b) ? a : b;
```

---

# Ưu điểm

Conditional expression giúp:

* code ngắn gọn
* phù hợp cho simple assignment
* thường dùng trong:

  * return statement
  * macro
  * inline logic

---

# Nested Conditional

Có thể lồng:

```c
x > 0 ? 1 : (x < 0 ? -1 : 0)
```

Nhưng:

* dễ khó đọc
* nên hạn chế nesting sâu

---

# Short-circuit Reminder

Conditional expression cũng chỉ evaluate:

* một trong hai nhánh

Ví dụ:

```c
condition ? func1() : func2()
```

Chỉ:

* `func1()`
  hoặc:
* `func2()`

được thực thi.

---

# 2.12 Precedence and Order of Evaluation

# Operator Precedence

Precedence xác định:

* toán tử nào được thực hiện trước

Ví dụ:

```c
x = a + b * c;
```

thì:

```text
*
```

thực hiện trước:

```text
+
```

---

# Một vài precedence quan trọng

| Operator    | Priority |   |      |
| ----------- | -------- | - | ---- |
| `()`        | cao      |   |      |
| `++ --`     | cao      |   |      |
| `* / %`     | cao      |   |      |
| `+ -`       | thấp hơn |   |      |
| `< <= > >=` | tiếp     |   |      |
| `== !=`     | tiếp     |   |      |
| `&&`        | tiếp     |   |      |
| `           |          | ` | tiếp |
| `?:`        | thấp     |   |      |
| `=`         | rất thấp |   |      |

---

# Associativity

Ví dụ:

```c
a = b = c = 0;
```

được evaluate:

```text
right -> left
```

---

# Order of Evaluation

Quan trọng:

* precedence KHÔNG đồng nghĩa:

```text
evaluation order
```

Ví dụ nguy hiểm:

```c
i = i++;
```

hoặc:

```c
a[i] = i++;
```

Có thể:

* undefined behavior
* compiler dependent

---

# Safe Practice

Nên:

* tránh modify cùng biến nhiều lần trong 1 expression

Ví dụ tốt:

```c
++i;
x = i;
```

---

# Ý tưởng bài Exercise 2-10

Bài yêu cầu:

* viết lại hàm:

```c
lower()
```

nhưng:

* dùng conditional expression
* thay cho:

```c
if-else
```

---

# Ý tưởng xử lý

## Bước 1 — Kiểm tra chữ hoa

```c
c >= 'A' && c <= 'Z'
```

Nếu đúng:

* ký tự nằm trong vùng uppercase ASCII

---

# ASCII Reminder

```text
'A' = 65
'Z' = 90

'a' = 97
'z' = 122
```

Khoảng cách:

```text
'a' - 'A' = 32
```

---

# Bước 2 — Chuyển sang lowercase

```c
c + ('a' - 'A')
```

Ví dụ:

```text
'A' + 32 = 'a'
```

---

# Bước 3 — Dùng conditional expression

```c
(condition) ? value_if_true : value_if_false
```

Kết quả:

```c
return (c >= 'A' && c <= 'Z')
       ? (c + ('a' - 'A'))
       : c;
```

---

# Ý tưởng quan trọng

Nếu:

* là uppercase:

  * convert
* không phải uppercase:

  * giữ nguyên

Do đó:

* số
* khoảng trắng
* lowercase
* ký tự đặc biệt

đều không bị thay đổi.

---

# Compile

```bash
gcc e10.c -o e10
```

# Run

```bash
./e10
```

---

# Example Output

```text
Enter a string: HELLO World 123

Lowercase result: hello world 123
```

---

# Kết quả đạt được

Chương trình:

* chuyển uppercase thành lowercase
* sử dụng:

```c
? :
```

thay cho:

```c
if-else
```

* áp dụng:

  * ASCII arithmetic
  * conditional expression
  * logical operators
  * precedence rules

để xử lý ký tự ngắn gọn và hiệu quả

```
```

