#include "dashboard.h"

#include <stdio.h>

#include "../../../src/services/terminal/terminal.h"

void renderMusicDashboard(const char* filename, const char* status)
{
    clearScreen();

    printf(
        "=====================================\n"
        "          SwiftMusic\n"
        "=====================================\n\n");

    printf("Song    : %s\n", filename);
    printf("Status  : %s\n\n", status);

    printf(
        "[P] Pause\n"
        "[R] Resume\n"
        "[Q] Quit\n"
        "\n=====================================\n");

    fflush(stdout);
}
