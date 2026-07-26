#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "theme.h"
#define THEME_FILE ".swiftshell_theme"

Theme catppuccinTheme =
{
    .name       = "catppuccin",

    .background = "\033[48;2;30;30;46m",
    .foreground = "\033[38;2;205;214;244m",

    .primary    = "\033[38;2;203;166;247m",
    .secondary  = "\033[38;2;137;180;250m",
    .accent     = "\033[38;2;245;194;231m",

    .success    = "\033[38;2;166;227;161m",
    .warning    = "\033[38;2;249;226;175m",
    .error      = "\033[38;2;243;139;168m",

    .bold       = "\033[1m",
    .italic     = "\033[3m",
    .underline  = "\033[4m",
    .reset      = "\033[0m"
};

Theme draculaTheme =
{
    .name       = "dracula",

    .background = "\033[48;2;40;42;54m",
    .foreground = "\033[38;2;248;248;242m",

    .primary    = "\033[38;2;189;147;249m",
    .secondary  = "\033[38;2;139;233;253m",
    .accent     = "\033[38;2;255;121;198m",

    .success    = "\033[38;2;80;250;123m",
    .warning    = "\033[38;2;241;250;140m",
    .error      = "\033[38;2;255;85;85m",

    .bold       = "\033[1m",
    .italic     = "\033[3m",
    .underline  = "\033[4m",
    .reset      = "\033[0m"
};

Theme gruvboxTheme =
{
    .name       = "gruvbox",

    .background = "\033[48;2;40;40;40m",
    .foreground = "\033[38;2;235;219;178m",

    .primary    = "\033[38;2;215;153;33m",
    .secondary  = "\033[38;2;131;165;152m",
    .accent     = "\033[38;2;211;134;155m",

    .success    = "\033[38;2;184;187;38m",
    .warning    = "\033[38;2;250;189;47m",
    .error      = "\033[38;2;251;73;52m",

    .bold       = "\033[1m",
    .italic     = "\033[3m",
    .underline  = "\033[4m",
    .reset      = "\033[0m"
};

Theme nordTheme =
{
    .name       = "nord",

    .background = "\033[48;2;46;52;64m",
    .foreground = "\033[38;2;216;222;233m",

    .primary    = "\033[38;2;136;192;208m",
    .secondary  = "\033[38;2;129;161;193m",
    .accent     = "\033[38;2;180;142;173m",

    .success    = "\033[38;2;163;190;140m",
    .warning    = "\033[38;2;235;203;139m",
    .error      = "\033[38;2;191;97;106m",

    .bold       = "\033[1m",
    .italic     = "\033[3m",
    .underline  = "\033[4m",
    .reset      = "\033[0m"
};

Theme monoTheme =
{
    .name       = "mono",

    .background = "\033[40m",
    .foreground = "\033[37m",

    .primary    = "\033[97m",
    .secondary  = "\033[37m",
    .accent     = "\033[97m",

    .success    = "\033[97m",
    .warning    = "\033[37m",
    .error      = "\033[97m",

    .bold       = "\033[1m",
    .italic     = "\033[3m",
    .underline  = "\033[4m",
    .reset      = "\033[0m"
};

Theme *currentTheme = &catppuccinTheme;

void initTheme(void)
{
    currentTheme = &catppuccinTheme;
}

Theme *getTheme(void)
{
    return currentTheme;
}

int setTheme(const char *name)
{
    if(strcmp(name, "catppuccin") == 0)
        currentTheme = &catppuccinTheme;

    else if(strcmp(name, "dracula") == 0)
        currentTheme = &draculaTheme;

    else if(strcmp(name, "gruvbox") == 0)
        currentTheme = &gruvboxTheme;

    else if(strcmp(name, "nord") == 0)
        currentTheme = &nordTheme;

    else if(strcmp(name, "mono") == 0)
        currentTheme = &monoTheme;

    else
        return -1;

    applyTheme();

    return 0;
}

void applyTheme(void)
{
    printf("%s", currentTheme->background);
    printf("%s", currentTheme->foreground);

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
    printf("  catppuccin\n");
    printf("  dracula\n");
    printf("  gruvbox\n");
    printf("  nord\n");
    printf("  mono\n");
    printf("\n");
}

void saveTheme(void)
{
    const char *home = getenv("HOME");
    if(home == NULL)
        return;

    char path[512];
    snprintf(path,sizeof(path),"%s/%s",home,THEME_FILE);

    FILE *file = fopen(path, "w");
    if(file == NULL)
        return;

    fprintf(file, "%s\n", currentTheme->name);
    fclose(file);
}


void loadTheme(void)
{
    const char *home = getenv("HOME");
    if(home == NULL)
    {
        initTheme();
        return;
    }

    char path[512];
    snprintf(path,sizeof(path),"%s/%s",home,THEME_FILE);

    FILE *file = fopen(path, "r");
    if(file == NULL)
    {
        initTheme();
        return;
    }

    char name[64];
    if(fgets(name, sizeof(name), file) != NULL)
    {
        name[strcspn(name, "\n")] = '\0';
        if(setTheme(name) != 0)
            initTheme();
    }
    fclose(file);
}