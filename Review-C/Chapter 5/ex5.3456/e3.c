// Exercise 5-3

#include <stdio.h>

/* my_strcat: concatenate t to end of s */
void my_strcat(char *s, char *t)
{
    /* move s to end of string */
    while (*s != '\0')
        s++;

    /* copy t */
    while ((*s++ = *t++) != '\0')
        ;
}

int main(void)
{
    char s[100] = "Hello";
    char t[] = " World!";

    printf("Before strcat:\n");
    printf("s = %s\n", s);
    printf("t = %s\n\n", t);

    my_strcat(s, t);

    printf("After strcat:\n");
    printf("s = %s\n", s);

    return 0;
}
