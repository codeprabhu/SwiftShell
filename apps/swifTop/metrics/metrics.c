#include "metrics.h"

#include "cpu.h"
#include "disk.h"
#include "memory.h"
#include "process.h"
#include "threads.h"

void collectMetrics(SystemStats* stats)
{
    stats->cpuUsage = getCPUUsage();
    stats->ramUsage = getRAMUsage();
    stats->diskUsage = getDiskUsage();
    stats->processCount = getProcessCount();
    stats->threadCount = getThreadCount();
}
