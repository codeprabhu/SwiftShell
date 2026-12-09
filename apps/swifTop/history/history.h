#ifndef HISTORY_H
#define HISTORY_H

#define HISTORY_SIZE 60

#include "../models/system_stats.h"

typedef struct
{
    float cpu[HISTORY_SIZE];
    float ram[HISTORY_SIZE];
    float disk[HISTORY_SIZE];
    int current;

} History;

void initHistory(History* history);

void addSample(History* history, SystemStats* stats);

#endif
