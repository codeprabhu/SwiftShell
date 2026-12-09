#include "threads.h"

#include <ctype.h>
#include <dirent.h>
#include <stdio.h>
#include <string.h>

int getThreadCount()
{
    DIR* proc = opendir("/proc");

    if (proc == NULL)
        return 0;

    struct dirent* entry;
    int totalThreads = 0;

    while ((entry = readdir(proc)) != NULL) {
        if (!isdigit(entry->d_name[0]))
            continue;

        char path[512];

        snprintf(path, sizeof(path), "/proc/%s/status", entry->d_name);

        FILE* fp = fopen(path, "r");

        if (fp == NULL)
            continue;

        char label[64];
        int threads = 0;

        while (fscanf(fp, "%63s", label) == 1) {
            if (strcmp(label, "Threads:") == 0) {
                if (fscanf(fp, "%d", &threads) != 1)
                    break;

                totalThreads += threads;
                break;
            }

            fscanf(fp, "%*[^\n]\n");
        }

        fclose(fp);
    }

    closedir(proc);

    return totalThreads;
}
