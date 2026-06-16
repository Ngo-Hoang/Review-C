// Exercise 5-12

#include <stdio.h>
#include <stdlib.h>

#define DEFAULT_M 1
#define DEFAULT_N 8

/* check if current position is a tab stop */
int is_tabstop(int pos, int m, int n)
{
    if (pos < m)
        return 0;

    return ((pos - m) % n) == 0;
}

/* ================= DETAB ================= */

void detab(FILE *fp, int m, int n)
{
    int c;
    int pos = 0;

    printf("=== DETAB MODE ===\n\n");

    while ((c = fgetc(fp)) != EOF) {

        if (c == '\t') {

            do {
                putchar(' ');
                pos++;
            } while (!is_tabstop(pos, m, n));

        } else {

            putchar(c);

            if (c == '\n')
                pos = 0;
            else
                pos++;
        }
    }
}

/* ================= ENTAB ================= */

void entab(FILE *fp, int m, int n)
{
    int c;
    int pos = 0;
    int space_count = 0;

    printf("=== ENTAB MODE ===\n\n");

    while ((c = fgetc(fp)) != EOF) {

        if (c == ' ') {

            space_count++;
            pos++;

            if (is_tabstop(pos, m, n)) {
                putchar('\t');
                space_count = 0;
            }

        } else {

            while (space_count > 0) {
                putchar(' ');
                space_count--;
            }

            putchar(c);

            if (c == '\n')
                pos = 0;
            else
                pos++;
        }
    }
}

int main(int argc, char *argv[])
{
    FILE *fp;

    int choice;

    /* default behavior */
    int m = DEFAULT_M;
    int n = DEFAULT_N;

    /* parse command line */
    if (argc >= 3) {

        if (argv[1][0] == '-')
            m = atoi(argv[1] + 1);

        if (argv[2][0] == '+')
            n = atoi(argv[2] + 1);
    }

    fp = fopen("input-e11.txt", "r");

    if (fp == NULL) {
        printf("Error: cannot open input-e11.txt\n");
        return 1;
    }

    printf("Tab settings:\n");
    printf("start column = %d\n", m);
    printf("tab interval = %d\n\n", n);

    printf("Choose mode:\n");
    printf("1. detab\n");
    printf("2. entab\n");
    printf("Enter choice: ");

    scanf("%d", &choice);

    printf("\n");

    if (choice == 1)
        detab(fp, m, n);
    else if (choice == 2)
        entab(fp, m, n);
    else
        printf("Invalid choice\n");

    fclose(fp);

    return 0;
}
