#include "ai.h"

#include <stdio.h>
#include <string.h>

/* Escapes characters that would otherwise break the shell command. */
static void escapePrompt(const char* prompt, char* out, size_t size)
{
    size_t i = 0;

    for (const char* p = prompt; *p != '\0' && i + 2 < size; p++) {
        if (*p == '"' || *p == '\\')
            out[i++] = '\\';

        out[i++] = *p;
    }
    out[i] = '\0';
}

void askAI(const char* prompt)
{
    char escaped[4096];
    char command[8192];

    escapePrompt(prompt, escaped, sizeof(escaped));

    snprintf(command, sizeof(command), "ollama run llama3:8b \"%s\"", escaped);

    printf("Thinking...\n\n");

    FILE* fp = popen(command, "r");
    if (fp == NULL) {
        printf("Failed to start Ollama.\n");
        return;
    }

    char buffer[512];
    while (fgets(buffer, sizeof(buffer), fp)) {
        printf("%s", buffer);
        fflush(stdout);
    }

    pclose(fp);
}