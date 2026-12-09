#include "swiftsays_plugin.h"

#include <stdio.h>
#include <string.h>

#include "formatter/formatter.h"
#include "services/swiftsays_service.h"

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

static void swiftsays_execute(int argc, char* argv[])
{
    const char* animal = NULL;
    const char* message = NULL;
    static char buffer[1024];
    size_t used = 0;
    buffer[0] = '\0';
    int start = 1;
    if (argc > 1 && strncmp(argv[1], "--", 2) == 0) {
        animal = argv[1] + 2;
        start = 2;
    }
    for (int i = start; i < argc; i++) {
        appendBounded(buffer, sizeof(buffer), &used, argv[i]);
        if (i != argc - 1)
            appendBounded(buffer, sizeof(buffer), &used, " ");
    }
    if (strlen(buffer) == 0)
        message = randomGreeting();
    else
        message = buffer;
    printSwiftsays(message, getAnimal(animal));
}

Plugin swiftsaysPlugin = {.name = "swiftsays",
                          .description = "SwiftShell mascot says things.",
                          .execute = swiftsays_execute};
