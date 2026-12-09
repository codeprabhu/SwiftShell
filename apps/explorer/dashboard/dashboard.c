#include "dashboard.h"

#include <stdio.h>

#include "../../../src/services/terminal/terminal.h"

void renderFileDashboard(const char* path, const FileEntry* entries, int count, int selected)
{
    clearScreen();

    printf("=========================================\n");
    printf("           Swift Explorer\n");
    printf("=========================================\n\n");

    printf("Path: %s\n\n", path);

    for (int i = 0; i < count; i++) {
        if (i == selected)
            printf("> ");
        else
            printf("  ");

        if (entries[i].isDirectory)
            printf("[DIR] ");
        else
            printf("      ");

        printf("%s\n", entries[i].name);
    }

    printf("\n");

    printf("W/S Navigate\nEnter Open Directory\nBackspace Parent Directory\nQ Quit\n");
}
