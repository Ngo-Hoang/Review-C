````md id="p1t9te"
# Exercise 2-5 — Function `any(s1, s2)`

# Review nhanh ý tưởng liên quan từ Exercise 2-4

Ở bài `squeeze(s1, s2)`:
- chương trình cần kiểm tra:
  - ký tự của `s1`
  - có tồn tại trong `s2` hay không

Nếu có:
- xóa ký tự đó khỏi `s1`

---

Bài `any(s1, s2)` dùng gần như cùng ý tưởng:
- duyệt từng ký tự của `s1`
- tìm xem ký tự đó có xuất hiện trong `s2` không

Khác biệt:
- `squeeze()`:
  - xóa ký tự
- `any()`:
  - trả về vị trí xuất hiện đầu tiên

---

# Ý tưởng thực hiện

## Bước 1 — Duyệt từng ký tự của `s1`

```c
for (i = 0; s1[i] != '\0'; ++i)
````

Ý nghĩa:

* đọc từng ký tự trong chuỗi chính

---

## Bước 2 — So sánh với toàn bộ `s2`

```c
for (j = 0; s2[j] != '\0'; ++j)
```

Mỗi ký tự:

```c
s1[i]
```

được so sánh với:

```c
s2[j]
```

---

## Bước 3 — Nếu tìm thấy ký tự giống nhau

```c
if (s1[i] == s2[j])
```

thì:

* trả về vị trí:

```c
i
```

ngay lập tức.

---

# Ý tưởng quan trọng

Do duyệt:

```c
s1
```

từ trái sang phải nên:

* kết quả đầu tiên tìm thấy
* cũng chính là vị trí xuất hiện đầu tiên

Điều này giúp:

* không cần duyệt tiếp
* tối ưu hơn

---

# So sánh với Exercise 2-4

## Exercise 2-4 (`squeeze`)

Nếu match:

* bỏ ký tự
* tiếp tục xử lý

Ví dụ:

```text
hello world
```

xóa:

```text
lo
```

→

```text
he wrd
```

---

## Exercise 2-5 (`any`)

Nếu match:

* dừng ngay
* trả về vị trí đầu tiên

Ví dụ:

```text
s1 = hello world
s2 = xyzod
```

Ký tự đầu tiên match:

```text
o
```

ở index:

```text
4
```

---

# Compile

```bash
gcc e5.c -o e5
```

# Run

```bash
./e5
```

---

# Example Output

```text
Enter string s1: hello world
Enter string s2: xyzod

First matching position: 4
```

---

# Example khác

```text
Enter string s1: abcdef
Enter string s2: xyz

No matching character found.
```

---

# Kết quả đạt được

Chương trình:

* duyệt chuỗi bằng nested loop
* tìm ký tự chung giữa:

  * `s1`
  * `s2`
* trả về:

  * vị trí đầu tiên nếu tìm thấy
  * `-1` nếu không tồn tại
* tái sử dụng ý tưởng:

  * character matching
  * nested loop searching
  * string traversal

tương tự Exercise 2-4

```
```

