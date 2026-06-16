// Exercise 5-5

#include <stdio.h>

/* my_strncpy: copy at most n characters of t to s */
void my_strncpy(char *s, char *t, int n)
{
    while (n > 0 && *t != '\0') {
        *s++ = *t++;
        n--;
    }

    while (n > 0) {
        *s++ = '\0';
        n--;
    }

    *s = '\0';
}

/* my_strncat: concatenate at most n chars of t to end of s */
void my_strncat(char *s, char *t, int n)
{
    while (*s != '\0')
        s++;

    while (n > 0 && *t != '\0') {
        *s++ = *t++;
        n--;
    }

    *s = '\0';
}

/* my_strncmp: compare at most n chars */
int my_strncmp(char *s, char *t, int n)
{
    while (n > 0 && *s == *t && *s != '\0') {
        s++;
        t++;
        n--;
    }

    if (n == 0)
        return 0;

    return *s - *t;
}

int main(void)
{
    char s1[100];

    char src1[] = "Programming";

    char s2[100] = "Hello";
    char src2[] = " World!";

    char s3[] = "Hello";
    char src3[] = "Help";

    int result;

    /* ================= strncpy ================= */

    printf("=== Test my_strncpy ===\n");

    printf("Input:\n");
    printf("Source string = \"%s\"\n", src1);
    printf("n = 5\n\n");

    my_strncpy(s1, src1, 5);

    printf("Output:\n");
    printf("Destination string = \"%s\"\n\n", s1);

    /* ================= strncat ================= */

    printf("=== Test my_strncat ===\n");

    printf("Input:\n");
    printf("Destination string = \"%s\"\n", s2);
    printf("Source string      = \"%s\"\n", src2);
    printf("n = 3\n\n");

    my_strncat(s2, src2, 3);

    printf("Output:\n");
    printf("Result string = \"%s\"\n\n", s2);

    /* ================= strncmp ================= */

    printf("=== Test my_strncmp ===\n");

    printf("Input:\n");
    printf("String 1 = \"%s\"\n", s3);
    printf("String 2 = \"%s\"\n", src3);
    printf("n = 3\n\n");

    result = my_strncmp(s3, src3, 3);

    printf("Output:\n");
    printf("Result = %d\n", result);

    if (result == 0)
        printf("Meaning: first 3 characters are equal\n\n");
    else
        printf("Meaning: strings are different\n\n");

    printf("Input:\n");
    printf("String 1 = \"%s\"\n", s3);
    printf("String 2 = \"%s\"\n", src3);
    printf("n = 5\n\n");

    result = my_strncmp(s3, src3, 5);

    printf("Output:\n");
    printf("Result = %d\n", result);

    if (result == 0)
        printf("Meaning: strings are equal\n");
    else if (result < 0)
        printf("Meaning: String 1 is lexicographically smaller\n");
    else
        printf("Meaning: String 1 is lexicographically greater\n");

    return 0;
}
