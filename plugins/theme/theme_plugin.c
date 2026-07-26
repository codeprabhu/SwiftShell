#include <stdio.h>
#include <string.h>

#include "theme_plugin.h"
#include "../src/theme.h"

static void theme_execute(int argc, char* argv[])
{
    if(argc < 2)
    {
        Theme *theme = getTheme();

        printf("\nCurrent theme: %s%s%s\n\n",
               theme->accent,
               theme->name,
               theme->reset);

        printf("Usage:\n");
        printf("  theme list\n");
        printf("  theme <name>\n\n");

        return;
    }

    if(strcmp(argv[1], "list") == 0)
    {
        listThemes();
        return;
    }

    if(setTheme(argv[1]) != 0)
    {
        Theme *theme = getTheme();

        printf("%sUnknown theme: %s%s\n",
               theme->error,
               argv[1],
               theme->reset);

        printf("Use 'theme list' to see available themes.\n");

        return;
    }

    saveTheme();

    /*
     * Clear the existing terminal contents so the old
     * background doesn't remain visible.
     */
    printf("\033[2J");
    printf("\033[H");

    applyTheme();

    Theme *theme = getTheme();

    printf("%s%sTheme changed to %s.%s\n\n",
           theme->bold,
           theme->success,
           theme->name,
           theme->reset);

    /*
     * reset above removes the background as well,
     * so restore the global theme afterwards.
     */
    applyTheme();
}

Plugin themePlugin =
{
    .name = "theme",
    .description = "Change the SwiftShell theme",
    .execute = theme_execute
};