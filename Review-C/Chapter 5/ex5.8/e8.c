// Exercise 5-8

#include <stdio.h>

static char daytab[2][13] = {
    /* non-leap year */
    {0,31,28,31,30,31,30,31,31,30,31,30,31},

    /* leap year */
    {0,31,29,31,30,31,30,31,31,30,31,30,31}
};

/* check leap year */
int is_leap(int year)
{
    return (year % 4 == 0 && year % 100 != 0)
           || (year % 400 == 0);
}

/* day_of_year: set day of year from month & day */
int day_of_year(int year, int month, int day)
{
    int i, leap;

    leap = is_leap(year);

    /* check valid month */
    if (month < 1 || month > 12)
        return -1;

    /* check valid day */
    if (day < 1 || day > daytab[leap][month])
        return -1;

    for (i = 1; i < month; i++)
        day += daytab[leap][i];

    return day;
}

/* month_day: set month and day from day of year */
int month_day(int year, int yearday, int *pmonth, int *pday)
{
    int i, leap;

    leap = is_leap(year);

    /* check valid yearday */
    if ((leap && (yearday < 1 || yearday > 366)) ||
        (!leap && (yearday < 1 || yearday > 365)))
        return -1;

    for (i = 1; yearday > daytab[leap][i]; i++)
        yearday -= daytab[leap][i];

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
    printf("year = 2024\n");
    printf("month = 2\n");
    printf("day = 29\n\n");

    result = day_of_year(2024, 2, 29);

    printf("Output:\n");

    if (result == -1)
        printf("Invalid date\n");
    else
        printf("Day of year = %d\n", result);

    printf("\n");

    /* invalid input */

    printf("Input:\n");
    printf("year = 2023\n");
    printf("month = 2\n");
    printf("day = 29\n\n");

    result = day_of_year(2023, 2, 29);

    printf("Output:\n");

    if (result == -1)
        printf("Invalid date\n");
    else
        printf("Day of year = %d\n", result);

    printf("\n");

    /* ================= month_day ================= */

    printf("=== Test month_day ===\n");

    printf("Input:\n");
    printf("year = 2024\n");
    printf("yearday = 60\n\n");

    result = month_day(2024, 60, &month, &day);

    printf("Output:\n");

    if (result == -1)
        printf("Invalid yearday\n");
    else
        printf("Month = %d\nDay = %d\n", month, day);

    printf("\n");

    /* invalid yearday */

    printf("Input:\n");
    printf("year = 2023\n");
    printf("yearday = 400\n\n");

    result = month_day(2023, 400, &month, &day);

    printf("Output:\n");

    if (result == -1)
        printf("Invalid yearday\n");
    else
        printf("Month = %d\nDay = %d\n", month, day);

    return 0;
}
