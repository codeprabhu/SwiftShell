#include "dashboard.h"

#include <stdio.h>
#include <time.h>

#include "../../../src/services/terminal/terminal.h"

static const char separator[] = "=====================================================";

static const int monthDays[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

static int isLeapYear(int year)
{
    if (year % 400 == 0)
        return 1;

    if (year % 100 == 0)
        return 0;

    return year % 4 == 0;
}

static int daysInMonth(int month, int year)
{
    if (month < 0 || month > 11)
        return 30;

    return monthDays[month] + (month == 1 && isLeapYear(year));
}

void renderCalendar(struct tm* current)
{
    clearScreen();

    char monthYear[64];

    strftime(monthYear, sizeof(monthYear), "%B %Y", current);

    printf(
        "=====================================================\n"
        "                 SwiftCalendar\n"
        "=====================================================\n\n");

    printf("                  %s\n\n", monthYear);

    printf(" Su Mo Tu We Th Fr Sa\n\n");

    struct tm first = *current;

    first.tm_mday = 1;

    mktime(&first);

    int firstDay = first.tm_wday;

    int days = daysInMonth(current->tm_mon, current->tm_year + 1900);

    time_t now = time(NULL);

    struct tm* todayPtr = localtime(&now);

    if (todayPtr == NULL)
        return;

    struct tm today = *todayPtr;

    for (int i = 0; i < firstDay; i++)
        printf("   ");

    for (int day = 1; day <= days; day++) {
        if (day == today.tm_mday && current->tm_mon == today.tm_mon &&
            current->tm_year == today.tm_year) {
            printf("[%2d]", day);
        } else {
            printf("%3d", day);
        }

        if ((firstDay + day) % 7 == 0)
            printf("\n");
    }

    printf("\n\n");

    printf("%s\n", separator);
    printf("[P] Previous Month\n");
    printf("[N] Next Month\n");
    printf("[Q] Quit\n");
    printf("%s\n", separator);
}
