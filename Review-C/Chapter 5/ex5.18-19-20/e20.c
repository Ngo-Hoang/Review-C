//Exercise 5-20

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAXTOKEN 100
#define MAXOUT 1000

enum {
    NAME,
    PARENS,
    BRACKETS
};

int tokentype;
char token[MAXTOKEN];
char name[MAXTOKEN];
char datatype[MAXTOKEN];
char out[MAXOUT];

int gettoken(void);
void dcl(void);
void dirdcl(void);

int main(void)
{
    while (gettoken() != EOF) {

        strcpy(datatype, token);
        strcpy(out, "");

        dcl();

        if (tokentype != '\n' && tokentype != EOF)
            printf("syntax error\n");
        else
            printf("%s: %s %s\n", name, out, datatype);
    }

    return 0;
}

void dcl(void)
{
    int ns = 0;

    while (gettoken() == '*')
        ns++;

    dirdcl();

    while (ns-- > 0)
        strcat(out, " pointer to");
}

void dirdcl(void)
{
    int type;

    if (tokentype == '(') {

        dcl();

        if (tokentype != ')')
            printf("error: missing )\n");
    }
    else if (tokentype == NAME) {
        strcpy(name, token);
    }
    else {
        printf("error: expected name or (dcl)\n");
    }

    while ((type = gettoken()) == PARENS ||
           type == BRACKETS) {

        if (type == PARENS) {

            strcat(out, " function");

            if (strlen(token) > 2) {
                strcat(out, " taking ");
                strcat(out, token + 1);

                size_t len = strlen(out);
                if (out[len - 1] == ')')
                    out[len - 1] = '\0';
            }

            strcat(out, " returning");
        }
        else {

            strcat(out, " array");
            strcat(out, token);
            strcat(out, " of");
        }
    }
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

        int next = getchar();

        if (next == ')') {
            strcpy(token, "()");
            return tokentype = PARENS;
        }

        *p++ = '(';
        *p++ = next;

        while ((c = getchar()) != ')' && c != EOF)
            *p++ = c;

        *p++ = ')';
        *p = '\0';

        return tokentype = PARENS;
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

        while (isalnum(c = getchar()) || c == '_')
            *p++ = c;

        *p = '\0';

        ungetc(c, stdin);

        return tokentype = NAME;
    }

    token[0] = c;
    token[1] = '\0';

    return tokentype = c;
}
