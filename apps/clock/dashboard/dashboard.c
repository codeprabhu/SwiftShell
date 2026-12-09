#include "dashboard.h"

#include <stdio.h>
#include <time.h>

#include "../../../src/services/terminal/terminal.h"
#include "../clock_app.h"

static void formatTime(int seconds, char* buffer)
{
    int hours = seconds / 3600;
    int minutes = (seconds % 3600) / 60;
    int secs = seconds % 60;

    sprintf(buffer, "%02d:%02d:%02d", hours, minutes, secs);
}

static void renderFooter(const char* const labels[], int count)
{
    printf("=====================================================\n");

    for (int i = 0; i < count; i++)
        printf("%s\n", labels[i]);

    printf("=====================================================\n");
}

void renderClockDashboard()
{
    clearScreen();

    time_t now = time(NULL);
    struct tm* t = localtime(&now);

    char timeString[32];
    char dateString[64];
    char dayString[32];

    strftime(timeString, sizeof(timeString), "%H:%M:%S", t);
    strftime(dayString, sizeof(dayString), "%A", t);
    strftime(dateString, sizeof(dateString), "%d %B %Y", t);

    printf("=====================================================\n");
    printf("                  SwiftClock\n");
    printf("=====================================================\n\n");

    printf("                 %s\n\n", timeString);

    printf("                 %s\n", dayString);
    printf("              %s\n\n", dateString);

    static const char* clockLabels[] = {"[C] Clock", "[T] Timer", "[S] Stopwatch", "[Q] Quit"};

    renderFooter(clockLabels, 4);
}

void renderTimerDashboard(ClockState* state)
{
    clearScreen();

    char buffer[32];

    formatTime(state->remainingSeconds, buffer);

    printf("=====================================================\n");
    printf("                    Timer\n");
    printf("=====================================================\n\n");

    printf("                 %s\n\n", buffer);

    if (state->running)
        printf("Status : Running\n\n");
    else
        printf("Status : Paused\n\n");

    static const char* timerLabels[] = {"[SPACE] Start / Pause", "[R] Reset", "[C] Clock",
                                        "[S] Stopwatch", "[Q] Quit"};

    renderFooter(timerLabels, 5);
}

void renderStopwatchDashboard(ClockState* state)
{
    clearScreen();

    char buffer[32];

    formatTime(state->elapsedSeconds, buffer);

    printf("=====================================================\n");
    printf("                  Stopwatch\n");
    printf("=====================================================\n\n");

    printf("                 %s\n\n", buffer);

    if (state->running)
        printf("Status : Running\n\n");
    else
        printf("Status : Paused\n\n");

    static const char* stopwatchLabels[] = {"[SPACE] Start / Pause", "[R] Reset", "[C] Clock",
                                            "[T] Timer", "[Q] Quit"};

    renderFooter(stopwatchLabels, 5);
}
