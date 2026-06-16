#include <stdio.h>

/* convert upper case to lower case using conditional expression */
int lower(int c)
{
    return (c >= 'A' && c <= 'Z') ? (c + ('a' - 'A')) : c;
}

int main()
{
    char str[100];
    int i;

    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);

    printf("\nLowercase result: ");

    for (i = 0; str[i] != '\0'; ++i)
        putchar(lower(str[i]));

    return 0;
}
