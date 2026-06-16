// Exercise 5-16

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAXLINES 5000
#define MAXLEN   1000

char *lineptr[MAXLINES];

/* flags */
int numeric = 0;
int reverse = 0;
int foldcase = 0;
int directory = 0;

/* ================= getline ================= */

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

/* ================= readlines ================= */

int readlines(char *lineptr[], int maxlines)
{
    int len;
    int nlines = 0;

    char line[MAXLEN];

    while ((len = my_getline(line, MAXLEN)) > 0) {

        if (nlines >= MAXLINES)
            return -1;

        line[len - 1] = '\0';

        lineptr[nlines] = malloc(strlen(line) + 1);

        if (lineptr[nlines] == NULL)
            return -1;

        strcpy(lineptr[nlines], line);

        nlines++;
    }

    return nlines;
}

/* ================= writelines ================= */

void writelines(char *lineptr[], int nlines, int reverse)
{
    int i;

    if (!reverse) {

        for (i = 0; i < nlines; i++)
            printf("%s\n", lineptr[i]);

    } else {

        for (i = nlines - 1; i >= 0; i--)
            printf("%s\n", lineptr[i]);
    }
}

/* ================= numcmp ================= */

int numcmp(const char *s1, const char *s2)
{
    double v1, v2;

    v1 = atof(s1);
    v2 = atof(s2);

    if (v1 < v2)
        return -1;
    else if (v1 > v2)
        return 1;
    else
        return 0;
}

/* ================= char filter ================= */

int valid_dir_char(char c)
{
    return isalnum((unsigned char)c)
           || c == ' ';
}

/* ================= comparison ================= */

int charcmp(const char *s1, const char *s2)
{
    char c1, c2;

    do {

        /* skip invalid chars in directory mode */
        if (directory) {

            while (*s1 && !valid_dir_char(*s1))
                s1++;

            while (*s2 && !valid_dir_char(*s2))
                s2++;
        }

        c1 = *s1;
        c2 = *s2;

        /* fold case */
        if (foldcase) {
            c1 = tolower((unsigned char)c1);
            c2 = tolower((unsigned char)c2);
        }

        if (c1 == c2) {

            if (*s1)
                s1++;

            if (*s2)
                s2++;
        }

    } while (c1 == c2 && c1 != '\0');

    return c1 - c2;
}

/* ================= swap ================= */

void swap(char *v[], int i, int j)
{
    char *temp;

    temp = v[i];
    v[i] = v[j];
    v[j] = temp;
}

/* ================= qsort ================= */

void my_qsort(char *v[],
              int left,
              int right,
              int (*comp)(const char *, const char *))
{
    int i, last;

    if (left >= right)
        return;

    swap(v, left, (left + right) / 2);

    last = left;

    for (i = left + 1; i <= right; i++) {

        if ((*comp)(v[i], v[left]) < 0)
            swap(v, ++last, i);
    }

    swap(v, left, last);

    my_qsort(v, left, last - 1, comp);
    my_qsort(v, last + 1, right, comp);
}

/* ================= main ================= */

int main(int argc, char *argv[])
{
    int nlines;
    int i;

    /* parse flags */

    for (i = 1; i < argc; i++) {

        if (strcmp(argv[i], "-n") == 0)
            numeric = 1;

        else if (strcmp(argv[i], "-r") == 0)
            reverse = 1;

        else if (strcmp(argv[i], "-f") == 0)
            foldcase = 1;

        else if (strcmp(argv[i], "-d") == 0)
            directory = 1;

        else {
            printf("Unknown option: %s\n", argv[i]);
            return 1;
        }
    }

    printf("Enter lines (Ctrl+D to stop):\n\n");

    nlines = readlines(lineptr, MAXLINES);

    if (nlines < 0) {
        printf("Input too large\n");
        return 1;
    }

    /* choose compare function */

    if (numeric)
        my_qsort(lineptr, 0, nlines - 1, numcmp);

    else
        my_qsort(lineptr, 0, nlines - 1, charcmp);

    printf("\n=== Sorted Output ===\n\n");

    writelines(lineptr, nlines, reverse);

    /* free memory */

    for (i = 0; i < nlines; i++)
        free(lineptr[i]);

    return 0;
}
