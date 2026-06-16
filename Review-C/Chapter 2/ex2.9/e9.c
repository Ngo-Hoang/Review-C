#include <stdio.h>

/* normal bitcount */
int bitcount(unsigned x)
{
    int count = 0;

    while (x != 0) {
        if (x & 1)
            ++count;

        x >>= 1;
    }

    return count;
}

/* faster version */
int fast_bitcount(unsigned x)
{
    int count = 0;

    while (x != 0) {
        x &= (x - 1);
        ++count;
    }

    return count;
}

/* print binary */
void print_binary(unsigned x)
{
    int i;

    for (i = sizeof(unsigned) * 8 - 1; i >= 0; --i) {

        printf("%d", (x >> i) & 1);

        if (i % 8 == 0)
            printf(" ");
    }

    printf("\n");
}

int main()
{
    unsigned x = 182;

    printf("x in binary:\n");
    print_binary(x);

    printf("\nNormal bitcount: %d\n", bitcount(x));
    printf("Fast bitcount: %d\n", fast_bitcount(x));

    return 0;
}
