#include "../include/parser.h"

#include <stdlib.h>
#include <string.h>

#define MAX_ARGS 64

ParsedCommand parseInput(char* input)
{
    ParsedCommand cmd;
    cmd.argc = 0;
    cmd.argv = malloc(sizeof(char*) * MAX_ARGS);

    for (char* token = strtok(input, " "); token != NULL; token = strtok(NULL, " "))
        cmd.argv[cmd.argc++] = strdup(token);

    return cmd;
}

void freeParsedCommand(ParsedCommand* cmd)
{
    for (int i = 0; i < cmd->argc; i++)
        free(cmd->argv[i]);

    free(cmd->argv);
}