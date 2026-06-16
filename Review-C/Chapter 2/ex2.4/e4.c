#include <stdio.h>

void squeeze(char s1[], char s2[])
{
    int i, j, k;
    int found;

    k = 0;

    for (i = 0; s1[i] != '\0'; ++i) {

        found = 0;

        /* check if s1[i] exists in s2 */
        for (j = 0; s2[j] != '\0'; ++j) {

            if (s1[i] == s2[j]) {
                found = 1;
                break;
            }
        }

        /* keep character if not found */
        if (!found) {
            s1[k] = s1[i];
            ++k;
        }
    }

    s1[k] = '\0';
}

int main()
{
    char s1[100];
    char s2[100];

    printf("Enter string s1: ");
    fgets(s1, sizeof(s1), stdin);

    printf("Enter string s2: ");
    fgets(s2, sizeof(s2), stdin);

    squeeze(s1, s2);

    printf("\nResult: %s", s1);

    return 0;
}
