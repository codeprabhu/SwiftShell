#include "neofetch_plugin.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/utsname.h>
#include <unistd.h>

static void neofetch_execute(int argc, char* argv[])
{
    (void) argc;
    (void) argv;
    struct utsname info;
    uname(&info);

    char hostname[256];
    gethostname(hostname, sizeof(hostname));

    FILE* fp;

    char cpu[256] = "Unknown";
    fp = fopen("/proc/cpuinfo", "r");
    if (fp) {
        char line[512];
        while (fgets(line, sizeof(line), fp)) {
            if (strncmp(line, "model name", 10) == 0) {
                char* colon = strchr(line, ':');
                if (colon) {
                    strcpy(cpu, colon + 2);
                    cpu[strcspn(cpu, "\n")] = '\0';
                }
                break;
            }
        }
        fclose(fp);
    }

    long totalRam = 0;
    fp = fopen("/proc/meminfo", "r");
    if (fp) {
        fscanf(fp, "MemTotal: %ld kB", &totalRam);
        fclose(fp);
    }

    char memory[64];
    snprintf(memory, sizeof(memory), "%.2f GB", totalRam / 1024.0 / 1024.0);

    const char* tree[] = {"          ／＞　 フ", "         | 　_　_|", "       ／` ミ＿xノ",
                          "      /　　　　 |",   "     /　 ヽ　　 ﾉ",  "    │　　|　|　|",
                          "／￣|　　 |　|　|",   "| (￣ヽ＿_ヽ_)__)",  "＼二つ"};

    /* One printf format per output line; the value is appended as its argument. */
    const struct
    {
        const char* format;
        const char* value;
    } fields[] = {{"%s@swiftshell", hostname},      {"---------------------------", ""},
                  {"OS        : %s", info.sysname}, {"Kernel    : %s", info.release},
                  {"Machine   : %s", info.machine}, {"Hostname  : %s", hostname},
                  {"CPU       : %.45s", cpu},       {"Memory    : %s", memory},
                  {"Shell     : SwiftShell", ""},   {"License   : MIT", ""},
                  {"Version   : v1.0.0", ""}};

    int treeCount = (int) (sizeof(tree) / sizeof(tree[0]));

    for (int i = 0; i < (int) (sizeof(fields) / sizeof(fields[0])); i++) {
        printf("\033[32m%-30s\033[0m", i < treeCount ? tree[i] : "");

        printf(fields[i].format, fields[i].value);

        printf("\n");
    }
}

Plugin neofetchPlugin = {.name = "neofetch",
                         .description = "SwiftShell system information",
                         .execute = neofetch_execute};
