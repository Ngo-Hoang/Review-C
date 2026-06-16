//Exersise 5-18

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAXTOKEN 100

enum { NAME, PARENS, BRACKETS };

int tokentype;
char token[MAXTOKEN];
char out[1000];
char name[MAXTOKEN];

int gettoken(void);
void dcl(void);
void dirdcl(void);
void recover(void);

int main(void)
{
    while (gettoken() != EOF) {
        strcpy(out, "");

        if (tokentype != NAME) {
            printf("error: expected datatype\n");
            recover();
            continue;
        }

        char datatype[MAXTOKEN];
        strcpy(datatype, token);

        dcl();

        if (tokentype != '\n') {
            printf("syntax error\n");
            recover();
            continue;
        }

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

        if (tokentype != ')') {
            printf("error: missing )\n");
            recover();
            return;
        }
    }
    else if (tokentype == NAME) {
        strcpy(name, token);
    }
    else {
        printf("error: expected name or (dcl)\n");
        recover();
        return;
    }

    while ((type = gettoken()) == PARENS || type == BRACKETS) {
        if (type == PARENS)
            strcat(out, " function returning");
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

    if (c == '(') {
        if ((c = getchar()) == ')') {
            strcpy(token, "()");
            return tokentype = PARENS;
        } else {
            ungetc(c, stdin);
            return tokentype = '(';
        }
    }
    else if (c == '[') {
        *p++ = '[';

        while ((*p++ = getchar()) != ']')
            ;

        *p = '\0';
        return tokentype = BRACKETS;
    }
    else if (isalpha(c)) {
        *p++ = c;

        while (isalnum(c = getchar()))
            *p++ = c;

        *p = '\0';
        ungetc(c, stdin);
        return tokentype = NAME;
    }
    else {
        token[0] = c;
        token[1] = '\0';
        return tokentype = c;
    }
}

/* Skip remainder of current input line */
void recover(void)
{
    int c;

    while ((c = getchar()) != '\n' && c != EOF)
        ;

    tokentype = '\n';
}
