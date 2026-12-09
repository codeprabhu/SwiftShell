#include "formatter.h"

#include <stdio.h>
#include <string.h>

static void rule(char c, int count)
{
    for (int i = 0; i < count; i++)
        printf("%c", c);
}

void printSwiftsays(const char* message, const char* animal)
{
    int len = strlen(message);

    printf(" ");
    rule('_', len + 2);
    printf("\n");
    printf("< %s >\n", message);
    printf(" ");
    rule('-', len + 2);
    printf("\n");
    printf("%s\n", animal);
}
