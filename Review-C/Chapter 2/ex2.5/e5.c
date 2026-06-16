#include <stdio.h>

int any(char s1[], char s2[])
{
    int i, j;

    for (i = 0; s1[i] != '\0'; ++i) {

        for (j = 0; s2[j] != '\0'; ++j) {

            /* found matching character */
            if (s1[i] == s2[j])
                return i;
        }
    }

    return -1;
}

int main()
{
    char s1[100];
    char s2[100];
    int pos;

    printf("Enter string s1: ");
    fgets(s1, sizeof(s1), stdin);

    printf("Enter string s2: ");
    fgets(s2, sizeof(s2), stdin);

    pos = any(s1, s2);

    if (pos >= 0)
        printf("\nFirst matching position: %d\n", pos);
    else
        printf("\nNo matching character found.\n");

    return 0;
}
