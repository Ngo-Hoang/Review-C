# 5.12 Complicated Declarations - Review Kiến Thức và Bài Tập e18 - e20

## 1. Kiến thức đã học

Trong ngôn ngữ C, khai báo (declaration) có thể trở nên rất phức tạp khi kết hợp:

- Pointer (`*`)
- Array (`[]`)
- Function (`()`)
- Qualifier (`const`, `volatile`)
- Storage class (`static`, `extern`)

Ví dụ:

```c
int *p;
char (*fp)(int, char);
int (*daytab)[13];
const char *strcpy(const char *s, const char *t);
```

Để hiểu các khai báo này, K&R giới thiệu chương trình:

- `dcl` : chuyển khai báo C sang mô tả bằng tiếng Anh.
- `undcl` : chuyển mô tả thành khai báo C.

---

## 2. Quy tắc đọc khai báo C

Nguyên tắc cơ bản:

1. Bắt đầu từ tên biến.
2. Nhìn sang phải trước.
3. Sau đó nhìn sang trái.
4. Dấu ngoặc có độ ưu tiên cao nhất.

Ví dụ:

```c
int *p;
```

Đọc:

```text
p is a pointer to int
```

---

Ví dụ:

```c
int (*p)[10];
```

Đọc:

```text
p is a pointer to array[10] of int
```

---

Ví dụ:

```c
char (*fp)(int, char);
```

Đọc:

```text
fp is a pointer to function(int, char) returning char
```

---

## 3. Vai trò của dcl và undcl

### dcl

Phân tích khai báo C:

```c
char (*fp)(int,char)
```

thành:

```text
fp: pointer to function taking int,char returning char
```

---

### undcl

Thực hiện chiều ngược lại:

Input:

```text
fp * () char
```

Output:

```c
char (*fp)()
```

---

# Exercise 5-18

## Đề bài

```text
Make dcl recover from input errors.
```

---

## Mục tiêu

Phiên bản gốc của `dcl` sẽ dừng hoặc cho kết quả không mong muốn khi gặp lỗi cú pháp.

Ví dụ:

```c
int (*bad[10]
```

Thiếu dấu:

```c
)
```

Sau khi gặp lỗi, chương trình không xử lý được các dòng tiếp theo.

---

## Ý tưởng thực hiện

Bổ sung cơ chế:

```c
recover()
```

Nhiệm vụ:

- Phát hiện lỗi cú pháp.
- Bỏ qua phần còn lại của dòng hiện tại.
- Tiếp tục đọc khai báo tiếp theo.

Pseudo code:

```text
Nếu phát hiện lỗi:
    In thông báo lỗi
    Đọc bỏ đến ký tự '\n'
    Quay lại vòng lặp chính
```

---

## Kiến thức vận dụng

### Recursive Descent Parsing

Các hàm:

```c
dcl()
dirdcl()
```

gọi đệ quy để phân tích cấu trúc khai báo.

---

### Error Recovery

Kỹ thuật thường dùng trong trình biên dịch:

```text
Error -> Skip -> Continue
```

giúp parser không bị dừng hoàn toàn.

---

# Exercise 5-19

## Đề bài

```text
Modify undcl so that it does not add redundant parentheses.
```

---

## Mục tiêu

Loại bỏ các dấu ngoặc không cần thiết.

Ví dụ:

Thay vì:

```c
(*x)
```

chỉ cần:

```c
*x
```

---

## Ý tưởng thực hiện

Khi gặp:

```text
*
```

chương trình phải quyết định:

### Có cần ngoặc?

Nếu biểu thức hiện tại chứa:

```text
()
[]
```

thì cần:

```c
(*x())
(*x[])
```

---

### Không cần ngoặc

Nếu chỉ là:

```c
x
```

thì:

```c
*x
```

là đủ.

---

Pseudo code:

```text
Nếu out chứa function hoặc array:
    thêm ngoặc
Ngược lại:
    không thêm ngoặc
```

---

## Kiến thức vận dụng

### Operator Precedence

Ưu tiên toán tử trong C:

```text
() []
*
```

Trong đó:

```text
() và []
```

có độ ưu tiên cao hơn:

```text
*
```

Do đó cần ngoặc để giữ đúng ý nghĩa khai báo.

---

# Exercise 5-20

## Đề bài

```text
Expand dcl to handle declarations with function argument types,
qualifiers like const, and so on.
```

---

## Mục tiêu

Mở rộng khả năng phân tích của `dcl`.

Hỗ trợ:

### Qualifier

```c
const
volatile
```

Ví dụ:

```c
const int *p;
```

---

### Storage Class

```c
static
extern
```

Ví dụ:

```c
static int count;
```

---

### Function Arguments

Ví dụ:

```c
char (*fp)(int, char);
```

---

## Ý tưởng thực hiện

Mở rộng:

```c
gettoken()
```

để nhận dạng:

```text
const
volatile
static
extern
```

---

Mở rộng xử lý:

```c
(int,char)
```

thành:

```text
function taking int,char
```

---

Ví dụ:

Input:

```c
const char *strcpy(const char *s,const char *t)
```

Output:

```text
strcpy:
pointer to function taking
const char *s,const char *t
returning const char
```

---

## Kiến thức vận dụng

### Tokenization

Tách chuỗi đầu vào thành:

```text
NAME
PARENS
BRACKETS
*
(
)
```

---

### Recursive Parsing

Cấu trúc:

```c
dcl()
    ↓
dirdcl()
    ↓
dcl()
```

cho phép phân tích các khai báo lồng nhau.

---

### Function Prototype Parsing

Phân tích:

```c
(int, char)
```

như danh sách tham số thay vì chỉ là:

```c
()
```

---

# Tổng kết

| Bài | Nội dung |
|-------|----------|
| e18 | Khôi phục sau lỗi cú pháp |
| e19 | Loại bỏ ngoặc thừa trong undcl |
| e20 | Hỗ trợ tham số hàm, qualifier và storage class |

---

# Compile và Run

## e18

Compile:

```bash
gcc -Wall -Wextra -std=c99 e18.c -o e18
```

Run:

```bash
./e18
```

---

## e19

Compile:

```bash
gcc -Wall -Wextra -std=c99 e19.c -o e19
```

Run:

```bash
./e19
```

---

## e20

Compile:

```bash
gcc -Wall -Wextra -std=c99 e20.c -o e20
```

Run:

```bash
./e20
```

---

## Chạy với file input

Ví dụ:

```bash
./e20 < input.txt
```

hoặc trên Windows:

```cmd
e20.exe < input.txt
```

---

# Kết luận

Ba bài tập e18, e19 và e20 giúp mở rộng chương trình phân tích khai báo C từ phiên bản cơ bản của K&R. Thông qua các bài này, người học được tiếp cận các kỹ thuật quan trọng trong xây dựng trình biên dịch như:

- Tokenization
- Recursive Descent Parsing
- Error Recovery
- Operator Precedence
- Function Prototype Parsing

Đây là những nền tảng quan trọng cho việc nghiên cứu Compiler, Interpreter và các công cụ phân tích mã nguồn trong tương lai.
