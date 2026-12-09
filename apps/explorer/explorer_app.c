#define _DEFAULT_SOURCE
#include "explorer_app.h"

#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "../src/services/terminal/terminal.h"
#include "dashboard/dashboard.h"
#include "services/file_service.h"

#define MAX_FILES 1024
#define KEY_BACKSPACE 127

void startExplorer()
{
    enableRawMode();

    char currentPath[PATH_MAX];

    if (getcwd(currentPath, sizeof(currentPath)) == NULL) {
        perror("getcwd");
        disableRawMode();
        return;
    }

    FileEntry entries[MAX_FILES];

    int selected = 0;

    int running = 1;

    while (running) {
        int count = loadDirectory(currentPath, entries, MAX_FILES);

        renderFileDashboard(currentPath, entries, count, selected);

        if (keyPressed()) {
            char key = readKey();

            switch (key) {
                case 'q':
                case 'Q':
                    running = 0;
                    break;

                case 'w':
                case 'W':
                    if (selected > 0)
                        selected--;
                    break;

                case 's':
                case 'S':
                    if (selected < count - 1)
                        selected++;
                    break;

                case '\n': {
                    if (entries[selected].isDirectory) {
                        char newPath[PATH_MAX];
                        int written = snprintf(newPath, sizeof(newPath), "%s/%s", currentPath,
                                               entries[selected].name);

                        if (written < 0 || (size_t) written >= sizeof(newPath)) {
                            printf("Too many files\n");
                            running = 0;
                            break;
                        }

                        strcpy(currentPath, newPath);
                        selected = 0;
                    }

                    break;
                }

                case KEY_BACKSPACE:
                case 8: {
                    char* lastSlash = strrchr(currentPath, '/');

                    if (lastSlash != NULL && lastSlash != currentPath)
                        *lastSlash = '\0';

                    selected = 0;
                    break;
                }
            }
        }

        usleep(100000);
    }

    disableRawMode();
}

App explorerApp = {
    .name = "explorer", .description = "Terminal file explorer", .run = startExplorer};
