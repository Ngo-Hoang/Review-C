// Exercise 5-10

#include <stdio.h>
#include <stdlib.h>

#define MAXVAL 100

int sp = 0;
double val[MAXVAL];

/* push value onto stack */
void push(double f)
{
    if (sp < MAXVAL)
        val[sp++] = f;
    else
        printf("Error: stack full\n");
}

/* pop value from stack */
double pop(void)
{
    if (sp > 0)
        return val[--sp];
    else {
        printf("Error: stack empty\n");
        return 0.0;
    }
}

int main(int argc, char *argv[])
{
    double op2;

    /* skip program name */
    while (--argc > 0) {

        argv++;

        /* operator */
        if ((*argv)[1] == '\0') {

            switch ((*argv)[0]) {

            case '+':
                push(pop() + pop());
                break;

            case '*':
                push(pop() * pop());
                break;

            case '-':
                op2 = pop();
                push(pop() - op2);
                break;

            case '/':
                op2 = pop();

                if (op2 != 0.0)
                    push(pop() / op2);
                else
                    printf("Error: division by zero\n");

                break;

            default:
                /* number */
                push(atof(*argv));
                break;
            }

        } else {
            /* multi-digit number */
            push(atof(*argv));
        }
    }

    printf("Result = %.2f\n", pop());

    return 0;
}
