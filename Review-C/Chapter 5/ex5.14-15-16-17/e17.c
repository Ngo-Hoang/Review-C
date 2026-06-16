// Exercise 5-17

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
int keyfield = 1;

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

        if (nlines >= maxlines)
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

/* ================= utilities ================= */

int valid_dir_char(char c)
{
    return isalnum((unsigned char)c) || c == ' ';
}

/* get pointer to field N (1-based) */
const char *get_field(const char *s, int field)
{
    int i = 1;

    while (*s && i < field) {

        if (*s == ' ') {

            while (*s == ' ')
                s++;

            i++;
        } else {
            s++;
        }
    }

    return s;
}

/* compare two strings with options */
int cmp(const char *s1, const char *s2)
{
    char c1, c2;

    do {

        if (directory) {

            while (*s1 && !valid_dir_char(*s1))
                s1++;

            while (*s2 && !valid_dir_char(*s2))
                s2++;
        }

        c1 = *s1;
        c2 = *s2;

        if (foldcase) {
            c1 = tolower((unsigned char)c1);
            c2 = tolower((unsigned char)c2);
        }

        if (c1 != c2)
            return c1 - c2;

        if (*s1) s1++;
        if (*s2) s2++;

    } while (c1 != '\0');

    return 0;
}

/* numeric compare */
int numcmp(const char *s1, const char *s2)
{
    double v1 = atof(s1);
    double v2 = atof(s2);

    if (v1 < v2) return -1;
    if (v1 > v2) return 1;
    return 0;
}

/* ================= swap ================= */

void swap(char *v[], int i, int j)
{
    char *t = v[i];
    v[i] = v[j];
    v[j] = t;
}

/* ================= quicksort ================= */

int compare_lines(char *a, char *b)
{
    const char *sa = get_field(a, keyfield);
    const char *sb = get_field(b, keyfield);

    if (numeric)
        return numcmp(sa, sb);

    return cmp(sa, sb);
}

void my_qsort(char *v[], int left, int right)
{
    int i, last;

    if (left >= right)
        return;

    swap(v, left, (left + right) / 2);

    last = left;

    for (i = left + 1; i <= right; i++) {

        if (compare_lines(v[i], v[left]) < 0)
            swap(v, ++last, i);
    }

    swap(v, left, last);

    my_qsort(v, left, last - 1);
    my_qsort(v, last + 1, right);
}

/* ================= print ================= */

void writelines(char *v[], int n)
{
    int i;

    if (!reverse) {

        for (i = 0; i < n; i++)
            printf("%s\n", v[i]);

    } else {

        for (i = n - 1; i >= 0; i--)
            printf("%s\n", v[i]);
    }
}

/* ================= main ================= */

int main(int argc, char *argv[])
{
    int nlines;
    int i;

    for (i = 1; i < argc; i++) {

        if (strcmp(argv[i], "-n") == 0)
            numeric = 1;

        else if (strcmp(argv[i], "-r") == 0)
            reverse = 1;

        else if (strcmp(argv[i], "-f") == 0)
            foldcase = 1;

        else if (strcmp(argv[i], "-d") == 0)
            directory = 1;

        else if (strncmp(argv[i], "-k", 2) == 0)
            keyfield = atoi(argv[i] + 2);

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

    my_qsort(lineptr, 0, nlines - 1);

    printf("\n=== Sorted Output ===\n\n");

    writelines(lineptr, nlines);

    for (i = 0; i < nlines; i++)
        free(lineptr[i]);

    return 0;
}
