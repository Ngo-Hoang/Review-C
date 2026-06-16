// Exercise 5-4

#include <stdio.h>

/* my_strlen: return length of string */
int my_strlen(char *s)
{
    char *p = s;

    while (*p != '\0')
        p++;

    return p - s;
}

/* strend: return 1 if t is at end of s */
int strend(char *s, char *t)
{
    int len_s = my_strlen(s);
    int len_t = my_strlen(t);

    /* t longer than s */
    if (len_t > len_s)
        return 0;

    /* move pointer to compare ending */
    s += (len_s - len_t);

    while (*s && *t) {
        if (*s != *t)
            return 0;

        s++;
        t++;
    }

    return 1;
}

int main(void)
{
    char s1[] = "Hello World";
    char t1[] = "World";

    char s2[] = "Programming";
    char t2[] = "gram";

    printf("Test 1:\n");
    printf("s = %s\n", s1);
    printf("t = %s\n", t1);
    printf("Result = %d\n\n", strend(s1, t1));

    printf("Test 2:\n");
    printf("s = %s\n", s2);
    printf("t = %s\n", t2);
    printf("Result = %d\n", strend(s2, t2));

    return 0;
}
