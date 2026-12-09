#include "clock_app.h"

#include <time.h>
#include <unistd.h>

#include "../include/app.h"
#include "../src/services/terminal/terminal.h"
#include "dashboard/dashboard.h"

#define TIMER_DEFAULT (15 * 60)

void startClock()
{
    enableRawMode();

    ClockMode mode = CLOCK_MODE;
    ClockState state = {0};

    state.remainingSeconds = TIMER_DEFAULT;

    int running = 1;

    while (running) {
        switch (mode) {
            case CLOCK_MODE:
                renderClockDashboard();
                break;

            case TIMER_MODE:
                renderTimerDashboard(&state);
                break;

            case STOPWATCH_MODE:
                renderStopwatchDashboard(&state);
                break;
        }

        if (keyPressed()) {
            char key = readKey();

            switch (key) {
                case 'c':
                case 'C':
                    mode = CLOCK_MODE;
                    break;

                case 't':
                case 'T':
                    mode = TIMER_MODE;
                    break;

                case 's':
                case 'S':
                    mode = STOPWATCH_MODE;
                    break;

                case ' ':
                    if (mode == CLOCK_MODE)
                        break;

                    if (state.running) {
                        state.running = 0;
                    } else {
                        state.running = 1;

                        /*
                         * For stopwatch, move startTime backwards
                         * by however much time was already elapsed.
                         */
                        if (mode == STOPWATCH_MODE) {
                            state.startTime = time(NULL) - state.elapsedSeconds;
                        } else {
                            state.startTime = time(NULL);
                        }
                    }

                    break;

                case 'r':
                case 'R':
                    state.running = 0;

                    if (mode == TIMER_MODE) {
                        state.remainingSeconds = TIMER_DEFAULT;
                    }

                    if (mode == STOPWATCH_MODE) {
                        state.elapsedSeconds = 0;
                        state.startTime = 0;
                    }

                    break;

                case 'q':
                case 'Q':
                    running = 0;
                    break;
            }
        }

        switch (mode) {
            case STOPWATCH_MODE:
                if (state.running) {
                    state.elapsedSeconds = time(NULL) - state.startTime;
                }
                break;

            case TIMER_MODE:
                if (state.running) {
                    int elapsed = time(NULL) - state.startTime;

                    state.remainingSeconds = TIMER_DEFAULT - elapsed;

                    if (state.remainingSeconds <= 0) {
                        state.remainingSeconds = 0;
                        state.running = 0;
                    }
                }
                break;

            default:
                break;
        }

        usleep(100000);
    }

    disableRawMode();
}

App clockApp = {.name = "clock", .description = "Clock, Timer and Stopwatch", .run = startClock};
