#include <stdio.h>

/* print binary representation */
void print_binary(unsigned x)
{
    int i;

    for (i = sizeof(unsigned) * 8 - 1; i >= 0; --i) {

        if ((x >> i) & 1)
            printf("1");
        else
            printf("0");

        if (i % 8 == 0)
            printf(" ");
    }

    printf("\n");
}

/* Exercise 2-6 */
unsigned setbits(unsigned x, int p, int n, unsigned y)
{
    unsigned mask;

    /* create mask for n bits */
    mask = ~(~0 << n);

    return (x & ~(mask << (p + 1 - n)))
         | ((y & mask) << (p + 1 - n));
}

/* Exercise 2-7 */
unsigned invert(unsigned x, int p, int n)
{
    unsigned mask;

    mask = ~(~0 << n);

    return x ^ (mask << (p + 1 - n));
}

/* Exercise 2-8 */
unsigned rightrot(unsigned x, int n)
{
    int bits;

    bits = sizeof(unsigned) * 8;

    n = n % bits;

    return (x >> n) | (x << (bits - n));
}

int main()
{
    unsigned x = 182;   /* 10110110 */
    unsigned y = 29;    /* 00011101 */

    printf("Original x:\n");
    print_binary(x);

    printf("\nOriginal y:\n");
    print_binary(y);

    /* Exercise 2-6 */
    printf("\n=== setbits(x, 5, 3, y) ===\n");
    print_binary(setbits(x, 5, 3, y));

    /* Exercise 2-7 */
    printf("\n=== invert(x, 5, 3) ===\n");
    print_binary(invert(x, 5, 3));

    /* Exercise 2-8 */
    printf("\n=== rightrot(x, 3) ===\n");
    print_binary(rightrot(x, 3));

    return 0;
}
