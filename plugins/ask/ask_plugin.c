#include "ask_plugin.h"

#include <stdio.h>

#include "../src/services/ai/ai.h"

/* Appends text to buffer without ever writing past size (terminator included). */
static void appendBounded(char* buffer, size_t size, size_t* used, const char* text)
{
    if (*used + 1 >= size)
        return;

    int written = snprintf(buffer + *used, size - *used, "%s", text);

    if (written < 0)
        return;

    if ((size_t) written >= size - *used)
        *used = size - 1;
    else
        *used += (size_t) written;
}

void ask_execute(int argc, char** argv)
{
    if (argc < 2) {
        printf("Usage: ask <prompt>\n");
        return;
    }

    char prompt[2048] = "";
    size_t used = 0;

    for (int i = 1; i < argc; i++) {
        appendBounded(prompt, sizeof(prompt), &used, argv[i]);

        if (i != argc - 1)
            appendBounded(prompt, sizeof(prompt), &used, " ");
    }

    askAI(prompt);
}

Plugin askPlugin = {.name = "ask", .description = "Local AI Assistant", .execute = ask_execute};
