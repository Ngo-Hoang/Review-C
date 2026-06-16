````md id="e23lmy"
# Exercise 2-4 — Alternative `squeeze(s1, s2)`

# 2.8 Increment and Decrement Operators

C cung cấp:
- increment operator:
```c
++
````

* decrement operator:

```c
--
```

Dùng để:

* tăng
* giảm

giá trị biến thêm 1.

---

# Prefix vs Postfix

## Prefix

```c
++i
--i
```

Ý nghĩa:

* thay đổi giá trị trước
* rồi mới sử dụng

Ví dụ:

```c
int i = 5;
int x = ++i;
```

Kết quả:

```text id="3rz8m2"
i = 6
x = 6
```

---

## Postfix

```c
i++
i--
```

Ý nghĩa:

* dùng giá trị trước
* rồi mới thay đổi

Ví dụ:

```c
int i = 5;
int x = i++;
```

Kết quả:

```text id="tq8uho"
i = 6
x = 5
```

---

# Reminder

Có thể hình dung:

| Expression | Meaning              |
| ---------- | -------------------- |
| `++i`      | increment before use |
| `i++`      | use before increment |

---

# Trong Loop

Rất thường dùng trong:

```c
for (i = 0; i < n; ++i)
```

hoặc:

```c
while (s[i++] != '\0')
```

---

# Efficiency Note

Trong C truyền thống:

```c
++i
```

thường được ưu tiên hơn:

```c
i++
```

vì:

* không cần tạo temporary value
* đặc biệt quan trọng với iterator/object lớn trong C++

Với kiểu integer bình thường:

* compiler hiện đại gần như tối ưu giống nhau

---

# Trong xử lý chuỗi

Increment/decrement xuất hiện rất nhiều khi:

* duyệt array
* duyệt string
* copy buffer
* thao tác pointer

Ví dụ:

```c
s1[k] = s1[i];
++k;
```

---

# Ý tưởng thực hiện bài `squeeze(s1, s2)`

Bài yêu cầu:

* xóa khỏi `s1`
* mọi ký tự xuất hiện trong `s2`

Ví dụ:

```text id="v7ff7n"
s1 = "hello world"
s2 = "lo"
```

Kết quả:

```text id="7s41ka"
"he wrd"
```

---

# Cách thực hiện

Chương trình dùng:

* 2 vòng lặp lồng nhau

---

## Bước 1 — Duyệt từng ký tự của `s1`

```c
for (i = 0; s1[i] != '\0'; ++i)
```

Ở đây:

```c
++i
```

dùng để:

* di chuyển sang ký tự tiếp theo

---

## Bước 2 — Kiểm tra ký tự có nằm trong `s2` không

```c
for (j = 0; s2[j] != '\0'; ++j)
```

Nếu:

```c
s1[i] == s2[j]
```

thì:

* đánh dấu found
* break

---

## Bước 3 — Copy ký tự hợp lệ

Nếu không tìm thấy:

```c
if (!found)
```

thì:

```c
s1[k] = s1[i];
++k;
```

Ý nghĩa:

* giữ lại ký tự
* tăng vị trí ghi tiếp theo

---

# Ý tưởng quan trọng

Chương trình dùng:

* `i` để đọc dữ liệu cũ
* `k` để ghi dữ liệu mới

Điều này giúp:

* xóa ký tự trực tiếp trên cùng array
* không cần buffer phụ

---

# Compile

```bash id="m8uln0"
gcc e4.c -o e4
```

# Run

```bash id="qlj6jg"
./e4
```

---

# Example Output

```text id="34j5ep"
Enter string s1: hello world
Enter string s2: lo

Result: he wrd
```

---

# Kết quả đạt được

Chương trình:

* duyệt string bằng increment operator
* kiểm tra ký tự bằng nested loop
* xóa đúng các ký tự xuất hiện trong `s2`
* thao tác trực tiếp trên cùng buffer
* sử dụng:

  * `++i`
  * `++j`
  * `++k`

để quản lý vị trí đọc/ghi dữ liệu

```
```

