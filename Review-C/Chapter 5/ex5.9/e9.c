// Exercise 5-9

#include <stdio.h>

static char daytab[2][13] = {
    {0,31,28,31,30,31,30,31,31,30,31,30,31},
    {0,31,29,31,30,31,30,31,31,30,31,30,31}
};

/* check leap year */
int is_leap(int year)
{
    return (year % 4 == 0 && year % 100 != 0)
           || (year % 400 == 0);
}

/* day_of_year using pointers */
int day_of_year(int year, int month, int day)
{
    int i;
    char *p;
    int leap;

    leap = is_leap(year);

    /* pointer to correct row */
    p = *(daytab + leap);

    /* error checking */
    if (month < 1 || month > 12)
        return -1;

    if (day < 1 || day > *(p + month))
        return -1;

    for (i = 1; i < month; i++)
        day += *(p + i);

    return day;
}

/* month_day using pointers */
int month_day(int year, int yearday, int *pmonth, int *pday)
{
    int i;
    char *p;
    int leap;

    leap = is_leap(year);

    p = *(daytab + leap);

    /* error checking */
    if ((!leap && (yearday < 1 || yearday > 365)) ||
        ( leap && (yearday < 1 || yearday > 366)))
        return -1;

    for (i = 1; yearday > *(p + i); i++)
        yearday -= *(p + i);

    *pmonth = i;
    *pday = yearday;

    return 0;
}

int main(void)
{
    int result;
    int month, day;

    /* ================= day_of_year ================= */

    printf("=== Test day_of_year ===\n");

    printf("Input:\n");
    printf("year  = 2024\n");
    printf("month = 3\n");
    printf("day   = 15\n\n");

    result = day_of_year(2024, 3, 15);

    printf("Output:\n");

    if (result == -1)
        printf("Invalid date\n");
    else
        printf("Day of year = %d\n", result);

    printf("\n");

    /* invalid input */

    printf("Input:\n");
    printf("year  = 2023\n");
    printf("month = 2\n");
    printf("day   = 30\n\n");

    result = day_of_year(2023, 2, 30);

    printf("Output:\n");

    if (result == -1)
        printf("Invalid date\n");
    else
        printf("Day of year = %d\n", result);

    printf("\n");

    /* ================= month_day ================= */

    printf("=== Test month_day ===\n");

    printf("Input:\n");
    printf("year    = 2024\n");
    printf("yearday = 100\n\n");

    result = month_day(2024, 100, &month, &day);

    printf("Output:\n");

    if (result == -1)
        printf("Invalid yearday\n");
    else {
        printf("Month = %d\n", month);
        printf("Day   = %d\n", day);
    }

    printf("\n");

    /* invalid yearday */

    printf("Input:\n");
    printf("year    = 2023\n");
    printf("yearday = 500\n\n");

    result = month_day(2023, 500, &month, &day);

    printf("Output:\n");

    if (result == -1)
        printf("Invalid yearday\n");
    else {
        printf("Month = %d\n", month);
        printf("Day   = %d\n", day);
    }

    return 0;
}
