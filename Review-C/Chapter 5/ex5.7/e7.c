// Exercise 5-7

#include <stdio.h>
#include <string.h>

#define MAXLINES 100
#define MAXLEN   1000
#define STORAGE  10000

/* read one line */
int my_getline(char *s, int lim)
{
    int c;
    char *start = s;

    while (--lim > 0 &&
           (c = getchar()) != EOF &&
           c != '\n') {

        *s++ = c;
    }

    if (c == '\n')
        *s++ = c;

    *s = '\0';

    return s - start;
}

/* readlines using storage from main */
int readlines(char *lineptr[], char *storage, int maxlines)
{
    int len, nlines;
    char line[MAXLEN];
    char *p = storage;

    nlines = 0;

    while ((len = my_getline(line, MAXLEN)) > 0) {

        if (nlines >= maxlines)
            return -1;

        /* remove newline */
        if (line[len - 1] == '\n') {
            line[len - 1] = '\0';
            len--;
        }

        /* copy line into storage */
        strcpy(p, line);

        lineptr[nlines++] = p;

        p += len + 1;
    }

    return nlines;
}

/* writelines */
void writelines(char *lineptr[], int nlines)
{
    int i;

    for (i = 0; i < nlines; i++)
        printf("%s\n", lineptr[i]);
}

int main(void)
{
    char *lineptr[MAXLINES];

    /* storage supplied by main */
    char storage[STORAGE];

    int nlines;

    printf("Enter text (Ctrl+D to stop):\n\n");

    nlines = readlines(lineptr, storage, MAXLINES);

    if (nlines < 0) {
        printf("Error: too many lines\n");
        return 1;
    }

    printf("\n=== Stored Lines ===\n");

    writelines(lineptr, nlines);

    return 0;
}
