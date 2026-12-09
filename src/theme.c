#include "theme.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define THEME_FILE ".swiftshell_theme"

/* Colors are ANSI truecolor escape sequences. bold/italic/underline/reset
 * are identical across themes, so they share the ATTR macro. */
#define ATTR "\033[1m", "\033[3m", "\033[4m", "\033[0m"

static Theme themes[] = {
    {"catppuccin", "\033[48;2;30;30;46m", "\033[38;2;205;214;244m", "\033[38;2;203;166;247m",
     "\033[38;2;137;180;250m", "\033[38;2;245;194;231m", "\033[38;2;166;227;161m",
     "\033[38;2;249;226;175m", "\033[38;2;243;139;168m", ATTR},

    {"dracula", "\033[48;2;40;42;54m", "\033[38;2;248;248;242m", "\033[38;2;189;147;249m",
     "\033[38;2;139;233;253m", "\033[38;2;255;121;198m", "\033[38;2;80;250;123m",
     "\033[38;2;241;250;140m", "\033[38;2;255;85;85m", ATTR},

    {"gruvbox", "\033[48;2;40;40;40m", "\033[38;2;235;219;178m", "\033[38;2;215;153;33m",
     "\033[38;2;131;165;152m", "\033[38;2;211;134;155m", "\033[38;2;184;187;38m",
     "\033[38;2;250;189;47m", "\033[38;2;251;73;52m", ATTR},

    {"nord", "\033[48;2;46;52;64m", "\033[38;2;216;222;233m", "\033[38;2;136;192;208m",
     "\033[38;2;129;161;193m", "\033[38;2;180;142;173m", "\033[38;2;163;190;140m",
     "\033[38;2;235;203;139m", "\033[38;2;191;97;106m", ATTR},

    {"mono", "\033[40m", "\033[37m", "\033[97m", "\033[37m", "\033[97m", "\033[97m", "\033[37m",
     "\033[97m", ATTR},
};

#define THEME_COUNT (sizeof(themes) / sizeof(themes[0]))

static Theme* currentTheme = &themes[0];

static Theme* findTheme(const char* name)
{
    for (size_t i = 0; i < THEME_COUNT; i++)
        if (strcmp(themes[i].name, name) == 0)
            return &themes[i];

    return NULL;
}

Theme* getTheme(void)
{
    return currentTheme;
}

int setTheme(const char* name)
{
    Theme* theme = findTheme(name);

    if (theme == NULL)
        return -1;

    currentTheme = theme;
    applyTheme();

    return 0;
}

void applyTheme(void)
{
    printf("%s%s", currentTheme->background, currentTheme->foreground);
    fflush(stdout);
}

void resetTheme(void)
{
    printf("\033[0m");
    fflush(stdout);
}

void listThemes(void)
{
    printf("\nAvailable themes:\n\n");

    for (size_t i = 0; i < THEME_COUNT; i++)
        printf("  %s\n", themes[i].name);

    printf("\n");
}

/* Builds "$HOME/.swiftshell_theme", or NULL when HOME is unavailable. */
static char* themeFilePath(char* path, size_t size)
{
    const char* home = getenv("HOME");

    if (home == NULL)
        return NULL;

    snprintf(path, size, "%s/%s", home, THEME_FILE);
    return path;
}

void saveTheme(void)
{
    char path[512];
    FILE* file;

    if (themeFilePath(path, sizeof(path)) == NULL)
        return;

    file = fopen(path, "w");
    if (file == NULL)
        return;

    fprintf(file, "%s\n", currentTheme->name);
    fclose(file);
}

void loadTheme(void)
{
    char path[512];
    char name[64];
    FILE* file;
    int loaded = 0;

    file = themeFilePath(path, sizeof(path)) ? fopen(path, "r") : NULL;

    if (file != NULL) {
        loaded = fgets(name, sizeof(name), file) != NULL;
        fclose(file);
    }

    if (loaded) {
        name[strcspn(name, "\n")] = '\0';
        if (setTheme(name) == 0)
            return;
    }

    currentTheme = &themes[0];
}