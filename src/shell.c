#include "../include/shell.h"

#include <stdio.h>
#include <string.h>

#include "../apps/app_loader.h"
#include "../include/app_manager.h"
#include "../include/dispatcher.h"
#include "../include/parser.h"
#include "../include/plugin_manager.h"
#include "../plugins/plugin_loader.h"

void startShell()
{
    char input[1024];

    loadPlugins();
    loadApps();

    int running = 1;
    while (running) {
        printf("swift> ");
        fflush(stdout);

        if (fgets(input, sizeof(input), stdin) == NULL)
            break;

        input[strcspn(input, "\n")] = '\0';

        ParsedCommand cmd = parseInput(input);
        running = dispatchCommand(&cmd);
        freeParsedCommand(&cmd);
    }
}