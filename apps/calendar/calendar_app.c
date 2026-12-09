#include "calendar_app.h"

#include <time.h>
#include <unistd.h>

#include "../src/services/terminal/terminal.h"
#include "dashboard/dashboard.h"

void startCalendar()
{
    enableRawMode();

    time_t now = time(NULL);

    struct tm* nowPtr = localtime(&now);

    if (nowPtr == NULL) {
        disableRawMode();
        return;
    }

    struct tm current = *nowPtr;

    int running = 1;

    while (running) {
        renderCalendar(&current);

        if (keyPressed()) {
            char key = readKey();

            switch (key) {
                case 'q':
                case 'Q':
                    running = 0;
                    break;

                case 'n':
                case 'N':
                case 'p':
                case 'P':
                    current.tm_mon += (key == 'p' || key == 'P') ? -1 : 1;
                    mktime(&current);
                    break;
            }
        }

        usleep(100000);
    }

    disableRawMode();
}

App calendarApp = {.name = "calendar", .description = "Interactive calendar", .run = startCalendar};
