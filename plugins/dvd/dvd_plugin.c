#include "dvd_plugin.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <time.h>
#include <unistd.h>

#include "../src/services/terminal/terminal.h"
#include "dashboard/dashboard.h"

#define DVD_WIDTH 24
/* Mirrors the dashboard logo height; dashboard.h only exposes renderDVD(). */
#define DVD_HEIGHT 6
#define DVD_COLOR_BASE 31
#define DEFAULT_TERMINAL_WIDTH 80
#define DEFAULT_TERMINAL_HEIGHT 24

static void dvd_execute(int argc, char** argv)
{
    (void) argc;
    (void) argv;
    enableRawMode();
    srand(time(NULL));
    struct winsize ws;
    int width = DEFAULT_TERMINAL_WIDTH;
    int height = DEFAULT_TERMINAL_HEIGHT;

    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0) {
        if (ws.ws_col > 0)
            width = ws.ws_col;
        if (ws.ws_row > 0)
            height = ws.ws_row;
    }

    int x = width / 2;
    int y = height / 2;
    int dx = 1;
    int dy = 1;
    int color = DVD_COLOR_BASE;
    int cornerHits = 0;
    int running = 1;
    while (running) {
        renderDVD(x, y, color, cornerHits);
        x += dx;
        y += dy;
        int bouncedX = 0;
        int bouncedY = 0;
        if (x <= 1 || x >= width - DVD_WIDTH) {
            dx *= -1;
            bouncedX = 1;
        }
        if (y <= 3 || y >= height - DVD_HEIGHT) {
            dy *= -1;
            bouncedY = 1;
        }
        if (bouncedX || bouncedY)
            color = DVD_COLOR_BASE + rand() % 6;

        if (bouncedX && bouncedY) {
            cornerHits++;
            printf("\a");
        }

        if (keyPressed()) {
            char key = readKey();

            if (key == 'q' || key == 'Q') {
                running = 0;
            }
        }

        usleep(50000);
    }
    disableRawMode();
    printf("\033[2J");
    printf("\033[H");
}

Plugin dvdPlugin = {.name = "dvd", .description = "Bouncing DVD logo", .execute = dvd_execute};
