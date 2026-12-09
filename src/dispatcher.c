#include "../include/dispatcher.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "../include/app_manager.h"
#include "../include/executor.h"
#include "../include/plugin_manager.h"

static int builtinExit(ParsedCommand* cmd)
{
    (void) cmd;
    return 0;
}

static int builtinCd(ParsedCommand* cmd)
{
    const char* path;

    if (cmd->argc < 2 || strcmp(cmd->argv[1], "~") == 0) {
        path = getenv("HOME");
        if (path == NULL) {
            fprintf(stderr, "cd: HOME not set\n");
            return 1;
        }
    } else
        path = cmd->argv[1];

    if (chdir(path) != 0)
        perror("cd");

    return 1;
}

static int builtinPlugins(ParsedCommand* cmd)
{
    (void) cmd;
    listPlugins();
    return 1;
}

static int builtinApps(ParsedCommand* cmd)
{
    (void) cmd;
    listApps();
    return 1;
}

typedef struct
{
    const char* name;
    int (*handler)(ParsedCommand*);
} Builtin;

static const Builtin builtins[] = {
    {"exit", builtinExit},
    {"cd", builtinCd},
    {"plugins", builtinPlugins},
    {"apps", builtinApps},
};

#define BUILTIN_COUNT (sizeof(builtins) / sizeof(builtins[0]))

int dispatchCommand(ParsedCommand* cmd)
{
    if (cmd->argc == 0)
        return 1;

    for (size_t i = 0; i < BUILTIN_COUNT; i++)
        if (strcmp(cmd->argv[0], builtins[i].name) == 0)
            return builtins[i].handler(cmd);

    Plugin* plugin = findPlugin(cmd->argv[0]);
    if (plugin) {
        plugin->execute(cmd->argc, cmd->argv);
        return 1;
    }

    App* app = findApp(cmd->argv[0]);
    if (app) {
        app->run();
        return 1;
    }

    executeExternal(cmd);
    return 1;
}