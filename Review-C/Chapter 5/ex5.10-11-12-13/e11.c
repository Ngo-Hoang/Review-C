// Exercise 5-11

#include <stdio.h>
#include <stdlib.h>

#define TABINC 8

/* check tab stop */
int is_tabstop(int pos, int argc, char *argv[])
{
    int i;

    /* default: every 8 columns */
    if (argc == 1)
        return (pos % TABINC) == 0;

    /* custom tab stops */
    for (i = 1; i < argc; i++) {
        if (pos == atoi(argv[i]))
            return 1;
    }

    return 0;
}

/* ================= DETAB ================= */

void detab(FILE *fp, int argc, char *argv[])
{
    int c;
    int pos = 0;

    printf("=== DETAB MODE ===\n\n");

    while ((c = fgetc(fp)) != EOF) {

        if (c == '\t') {

            do {
                putchar(' ');
                pos++;
            } while (!is_tabstop(pos, argc, argv));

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

void entab(FILE *fp, int argc, char *argv[])
{
    int c;
    int pos = 0;
    int space_count = 0;

    printf("=== ENTAB MODE ===\n\n");

    while ((c = fgetc(fp)) != EOF) {

        if (c == ' ') {

            space_count++;
            pos++;

            if (is_tabstop(pos, argc, argv)) {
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

    fp = fopen("input-e11.txt", "r");

    if (fp == NULL) {
        printf("Error: cannot open input-e11.txt\n");
        return 1;
    }

    printf("Choose mode:\n");
    printf("1. detab\n");
    printf("2. entab\n");
    printf("Enter choice: ");

    scanf("%d", &choice);

    printf("\n");

    if (choice == 1)
        detab(fp, argc, argv);
    else if (choice == 2)
        entab(fp, argc, argv);
    else
        printf("Invalid choice\n");

    fclose(fp);

    return 0;
}
