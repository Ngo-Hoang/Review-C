#include <stdio.h>

int htoi(char s[])
{
    int i = 0;
    int result = 0;
    int digit;

    /* skip optional 0x or 0X */
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X'))
        i = 2;

    while (s[i] != '\0' && s[i] != '\n') {

        if (s[i] >= '0' && s[i] <= '9')
            digit = s[i] - '0';

        else if (s[i] >= 'a' && s[i] <= 'f')
            digit = s[i] - 'a' + 10;

        else if (s[i] >= 'A' && s[i] <= 'F')
            digit = s[i] - 'A' + 10;

        else
            break;

        result = result * 16 + digit;
        ++i;
    }

    return result;
}

int main()
{
    char hex[100];

    printf("Enter hexadecimal number: ");
    fgets(hex, sizeof(hex), stdin);

    printf("Decimal value: %d\n", htoi(hex));

    return 0;
}
