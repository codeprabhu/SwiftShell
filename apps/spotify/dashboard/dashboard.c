#include "dashboard.h"

#include <stdio.h>
#include <string.h>

#include "../../../src/services/terminal/terminal.h"
#include "../plugins/ascii/ascii_service.h"

#define COVER_WIDTH 60

static void formatTime(int seconds, char* buffer)
{
    snprintf(buffer, 16, "%02d:%02d", seconds / 60, seconds % 60);
}

void drawProgressBar(int position, int length)
{
    const int width = 30;
    int filled = 0;
    char bar[128];
    int offset = 0;

    if (length > 0)
        filled = position * width / length;

    bar[offset++] = '[';

    for (int i = 0; i < width; i++) {
        const char* block = i < filled ? "█" : "░";
        size_t len = strlen(block);

        memcpy(bar + offset, block, len);
        offset += len;
    }

    bar[offset++] = ']';
    bar[offset] = '\0';

    printf("%s", bar);
}

void renderedDashboard(SpotifyTrack* track)
{
    clearScreen();

    printf("=============================================================\n");
    printf("                      🎵 Swiftify 🎵\n");
    printf("=============================================================\n\n");

    asciiImage("/tmp/swiftshell_cover.jpg", COVER_WIDTH);

    printf("\n");
    printf("♪ %s\n\n", track->title);
    printf("Artist : %s\n", track->artist);
    printf("Album  : %s\n\n", track->album);

    if (strcmp(track->status, "Playing") == 0)
        printf("▶ Playing\n\n");
    else if (strcmp(track->status, "Paused") == 0)
        printf("⏸ Paused\n\n");
    else
        printf("■ Stopped\n\n");

    char current[16];
    char total[16];

    formatTime(track->position, current);
    formatTime(track->length, total);

    drawProgressBar(track->position, track->length);

    printf("\n");
    printf("%s / %s\n", current, total);
    printf("\n");
    printf("=============================================================\n");
    printf(" [P]      Play / Pause\n");
    printf(" [B]      Back\n");
    printf(" [N]      Next\n");
    printf(" [Q]      Quit\n");
    printf("=============================================================\n");
}
