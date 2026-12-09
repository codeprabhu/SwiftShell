#include "history.h"

#include <string.h>

void initHistory(History* history)
{
    memset(history, 0, sizeof(*history));
}

void addSample(History* history, SystemStats* stats)
{
    history->cpu[history->current] = stats->cpuUsage;
    history->ram[history->current] = stats->ramUsage;
    history->disk[history->current] = stats->diskUsage;
    history->current++;

    if (history->current >= HISTORY_SIZE)
        history->current = 0;
}
