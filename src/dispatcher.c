#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#include "../include/dispatcher.h"
#include "../include/plugin_manager.h"
#include "../include/app_manager.h"
#include "../include/executor.h"

int dispatchCommand(ParsedCommand* cmd)
{
    if(cmd-> argc == 0)
        return 1;

    if(strcmp(cmd->argv[0], "exit") == 0)
        return 0;
    if(strcmp(cmd->argv[0], "cd") == 0)
    {
        const char* path;
        if(cmd->argc < 2 || strcmp(cmd->argv[1], "~") == 0)
        {
            path = getenv("HOME");
            if(path == NULL)
            {
                fprintf(stderr, "cd: HOME not set\n");
                return 1;
            }
        }
        else 
            path = cmd->argv[1];
        if(chdir(path)!= 0)
            perror("cd");
        return 1;
    }
    if(strcmp(cmd->argv[0], "plugins") == 0)
    {
        listPlugins();
        return 1;
    }
    if(strcmp(cmd->argv[0], "apps") == 0)
    {
        listApps();
        return 1;
    }
    Plugin* plugin = findPlugin(cmd->argv[0]);
    if(plugin)
    {
        plugin->execute(cmd->argc, cmd->argv);
        return 1;
    }

    App* app = findApp(cmd->argv[0]);
    if(app)
    {
        app-> run();
        return 1;
    }
    
    executeExternal(cmd);
    return 1;
}