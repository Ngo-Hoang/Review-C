// Exercise 5-6

#include <stdio.h>

#define MAXLINE 1000

/* my_getline: read a line into s, return length */
int my_getline(char *s, int lim)
{
    int c;
    char *start = s;

    while (--lim > 0 &&
           (c = getchar()) != EOF &&
           c != '\n') {

        *s = c;
        s++;
    }

    if (c == '\n') {
        *s = c;
        s++;
    }

    *s = '\0';

    return s - start;
}

int main(void)
{
    char line[MAXLINE];
    int len;

    printf("Enter a line:\n");

    len = my_getline(line, MAXLINE);

    printf("\n=== Result ===\n");
    printf("Input line : %s", line);
    printf("Length     : %d\n", len);

    return 0;
}
