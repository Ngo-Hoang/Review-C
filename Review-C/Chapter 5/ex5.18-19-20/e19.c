//Exercise 5-19

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAXTOKEN 100

enum { NAME, PARENS, BRACKETS };

int tokentype;
char token[MAXTOKEN];

int gettoken(void);

int main(void)
{
    char out[1000];

    if (gettoken() == EOF)
        return 0;

    strcpy(out, token);

    while (gettoken() != EOF && tokentype != '\n') {

        if (tokentype == PARENS || tokentype == BRACKETS) {
            strcat(out, token);
        }
        else if (tokentype == '*') {

            /*
             * Chỉ thêm ngoặc nếu out hiện tại
             * chứa () hoặc [].
             */
            if (strstr(out, "()") != NULL ||
                strchr(out, '[') != NULL) {

                char temp[1000];
                sprintf(temp, "(*%s)", out);
                strcpy(out, temp);
            }
            else {
                char temp[1000];
                sprintf(temp, "*%s", out);
                strcpy(out, temp);
            }
        }
        else if (tokentype == NAME) {
            char temp[1000];
            sprintf(temp, "%s %s", token, out);
            strcpy(out, temp);
        }
        else {
            printf("invalid input at %s\n", token);
            return 1;
        }
    }

    printf("%s\n", out);
    return 0;
}

int gettoken(void)
{
    int c;
    char *p = token;

    while ((c = getchar()) == ' ' || c == '\t')
        ;

    if (c == EOF)
        return EOF;

    if (c == '\n')
        return tokentype = '\n';

    if (c == '(') {
        if ((c = getchar()) == ')') {
            strcpy(token, "()");
            return tokentype = PARENS;
        }
        ungetc(c, stdin);
        token[0] = '(';
        token[1] = '\0';
        return tokentype = '(';
    }

    if (c == '[') {
        *p++ = '[';
        while ((*p++ = getchar()) != ']')
            ;
        *p = '\0';
        return tokentype = BRACKETS;
    }

    if (isalpha(c)) {
        *p++ = c;
        while (isalnum(c = getchar()))
            *p++ = c;
        *p = '\0';
        ungetc(c, stdin);
        return tokentype = NAME;
    }

    token[0] = c;
    token[1] = '\0';

    return tokentype = c;
}
