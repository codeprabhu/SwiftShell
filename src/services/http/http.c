#include "http.h"

#include <stdio.h>
#include <string.h>

int httpGet(const char* url, char* response, size_t maxSize)
{
    if (maxSize == 0)
        return -1;

    char command[1024];
    snprintf(command, sizeof(command), "curl -s \"%s\"", url);

    FILE* fp = popen(command, "r");
    if (fp == NULL)
        return -1;

    response[0] = '\0';

    char buffer[512];
    while (fgets(buffer, sizeof(buffer), fp)) {
        size_t used = strlen(response);
        if (used + strlen(buffer) + 1 >= maxSize)
            break;

        strcat(response, buffer);
    }

    pclose(fp);
    return 0;
}