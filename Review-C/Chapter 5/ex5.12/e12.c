// Exercise 5-1 & 5-2
#include <stdio.h>
#include <ctype.h>

#define BUFSIZE 100

char buf[BUFSIZE];
int bufp = 0;

/* push character back to input */
void ungetch(int c)
{
    if (bufp >= BUFSIZE)
        printf("ungetch: too many characters\n");
    else
        buf[bufp++] = c;
}

/* get a (possibly pushed back) character */
int getch(void)
{
    return (bufp > 0) ? buf[--bufp] : getchar();
}

/* Exercise 5-1 */
/* getint: get next integer from input into *pn */
int getint(int *pn)
{
    int c, sign;

    /* skip white space */
    while (isspace(c = getch()))
        ;

    if (!isdigit(c) && c != EOF && c != '+' && c != '-')
        return 0;

    sign = (c == '-') ? -1 : 1;

    /* xử lý + hoặc - không có digit phía sau */
    if (c == '+' || c == '-') {
        int d = getch();

        if (!isdigit(d)) {
            ungetch(d);   // trả lại ký tự kế tiếp
            ungetch(c);   // trả lại + hoặc -
            return 0;
        }

        c = d;
    }

    *pn = 0;

    while (isdigit(c)) {
        *pn = 10 * (*pn) + (c - '0');
        c = getch();
    }

    *pn *= sign;

    if (c != EOF)
        ungetch(c);

    return c;
}

/* Exercise 5-2 */
/* getfloat: get next floating-point number into *pf */
int getfloat(float *pf)
{
    int c, sign;
    float power;

    while (isspace(c = getch()))
        ;

    if (!isdigit(c) && c != EOF && c != '+' && c != '-'
        && c != '.')
        return 0;

    sign = (c == '-') ? -1 : 1;

    if (c == '+' || c == '-') {
        int d = getch();

        if (!isdigit(d) && d != '.') {
            ungetch(d);
            ungetch(c);
            return 0;
        }

        c = d;
    }

    *pf = 0.0;

    /* phần nguyên */
    while (isdigit(c)) {
        *pf = 10.0 * (*pf) + (c - '0');
        c = getch();
    }

    /* phần thập phân */
    if (c == '.') {
        c = getch();

        power = 1.0;

        while (isdigit(c)) {
            *pf = 10.0 * (*pf) + (c - '0');
            power *= 10.0;
            c = getch();
        }

        *pf /= power;
    }

    *pf *= sign;

    if (c != EOF)
        ungetch(c);

    return c;
}

int main(void)
{
    int n;
    float f;

    printf("=== Test getint ===\n");
    printf("Nhap integer: ");

    if (getint(&n))
        printf("Integer = %d\n", n);
    else
        printf("Khong hop le\n");

    /* clear newline */
    while (getchar() != '\n')
        ;

    printf("\n=== Test getfloat ===\n");
    printf("Nhap float: ");

    if (getfloat(&f))
        printf("Float = %f\n", f);
    else
        printf("Khong hop le\n");

    return 0;
}
