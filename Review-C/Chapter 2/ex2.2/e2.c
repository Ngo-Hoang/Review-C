#include <stdio.h>

#define MAXLINE 1000

int main()
{
    int c, i;
    char s[MAXLINE];

    i = 0;

    /* equivalent without using && or || */
    while (1) {

        if (i >= MAXLINE - 1)
            break;

        c = getchar();

        if (c == EOF)
            break;

        if (c == '\n')
            break;

        s[i] = c;
        ++i;
    }

    s[i] = '\0';

    printf("\nInput string: %s\n", s);

    return 0;
}
