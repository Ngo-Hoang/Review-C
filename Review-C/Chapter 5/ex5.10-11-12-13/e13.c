// Exercise 5-13

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXLINES 1000
#define MAXLEN   1000
#define DEFAULT_N 10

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

int main(int argc, char *argv[])
{
    char *lineptr[MAXLINES];

    char line[MAXLEN];

    int n = DEFAULT_N;

    int nlines = 0;

    int i;
    int start;

    /* parse argument */
    if (argc == 2) {

        if (argv[1][0] == '-') {

            n = atoi(argv[1] + 1);

            if (n <= 0) {
                printf("Invalid n value\n");
                return 1;
            }
        }
    }

    printf("Enter text (Ctrl+D to stop):\n\n");

    /* read lines */
    while (my_getline(line, MAXLEN) > 0) {

        if (nlines >= MAXLINES) {
            printf("Too many lines\n");
            return 1;
        }

        lineptr[nlines] = malloc(strlen(line) + 1);

        if (lineptr[nlines] == NULL) {
            printf("Memory allocation failed\n");
            return 1;
        }

        strcpy(lineptr[nlines], line);

        nlines++;
    }

    printf("\n=== Last %d lines ===\n\n", n);

    /* determine starting line */
    if (nlines > n)
        start = nlines - n;
    else
        start = 0;

    /* print last n lines */
    for (i = start; i < nlines; i++)
        printf("%s", lineptr[i]);

    /* free memory */
    for (i = 0; i < nlines; i++)
        free(lineptr[i]);

    return 0;
}
