#include "dashboard.h"

#include <stdio.h>
#include <unistd.h>

#include "../../../src/services/terminal/terminal.h"
#include "../history/history.h"
#include "../metrics/metrics.h"
#include "../models/system_stats.h"
#include "../widgets/graph.h"

#define GRAPH_WIDTH HISTORY_SIZE
#define WIDTH (GRAPH_WIDTH + 3)

#define RESET "\033[0m"
#define CYAN "\033[36m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"

#define TITLE "SwiftTop v1.0"
#define TITLE_LENGTH ((int) sizeof(TITLE) - 1)

void drawHorizontal(const char* left, const char* middle, const char* right)
{
    char run[WIDTH * 3 + 1];
    int offset = 0;

    for (int i = 0; i < WIDTH; i++)
        offset += snprintf(run + offset, sizeof(run) - offset, "%s", middle);

    printf("%s%s%s\n", left, run, right);
}

void drawEmptyLine()
{
    printf("│%-*s│\n", WIDTH, "");
}

void renderHeader()
{
    drawHorizontal("┌", "─", "┐");
    printf("│%*s%s%*s│\n", (WIDTH - TITLE_LENGTH + 1) / 2, "", TITLE,
           WIDTH - ((WIDTH - TITLE_LENGTH + 1) / 2) - TITLE_LENGTH, "");
    drawHorizontal("├", "─", "┤");
}

void renderWidgets(SystemStats* stats, History* history)
{
    const struct
    {
        const char* label;
        const float* usage;
        const float* values;
        const char* color;
    } widgets[] = {
        {"CPU Usage : ", &stats->cpuUsage, history->cpu, GREEN},
        {"RAM Usage : ", &stats->ramUsage, history->ram, YELLOW},
        {"Disk Usage:", &stats->diskUsage, history->disk, CYAN},
    };

    int widgetCount = (int) (sizeof(widgets) / sizeof(widgets[0]));

    for (int i = 0; i < widgetCount; i++) {
        printf("│ %s%5.1f%%%44s│\n", widgets[i].label, *widgets[i].usage, "");

        printf("│ ");
        printf("%s", widgets[i].color);
        drawLineGraph(history, widgets[i].values);
        printf("%s", RESET);
        printf("  │\n");
    }
}

void renderSystemWidget(SystemStats* stats)
{
    printf("│ Processes :  %-49d│\n", stats->processCount);
    printf("│ Threads   :  %-49d│\n", stats->threadCount);
}

void renderFooter()
{
    drawHorizontal("├", "─", "┤");
    printf("│ Press [Q] to Quit%-*s│\n", WIDTH - 18, "");
    drawHorizontal("└", "─", "┘");
}

void renderDashboard(SystemStats* stats, History* history)
{
    clearScreen();
    renderHeader();
    renderWidgets(stats, history);
    drawEmptyLine();
    renderSystemWidget(stats);
    renderFooter();
}

void startDashboard()
{
    enableRawMode();
    SystemStats stats;
    History history;

    initHistory(&history);

    int running = 1;
    while (running) {
        if (keyPressed()) {
            char key = readKey();
            if (key == 'q' || key == 'Q')
                running = 0;
        }

        collectMetrics(&stats);
        addSample(&history, &stats);
        renderDashboard(&stats, &history);
        usleep(100000);
    }

    disableRawMode();
}
