#include "theme_plugin.h"

#include <stdio.h>
#include <string.h>

#include "../../src/services/terminal/terminal.h"
#include "../src/theme.h"

static void theme_execute(int argc, char* argv[])
{
    if (argc < 2) {
        Theme* theme = getTheme();

        printf("\nCurrent theme: %s%s%s\n\n", theme->accent, theme->name, theme->reset);

        printf("Usage:\n");
        printf("  theme list\n");
        printf("  theme <name>\n\n");
        return;
    }

    if (strcmp(argv[1], "list") == 0) {
        listThemes();
        return;
    }

    if (setTheme(argv[1]) != 0) {
        Theme* theme = getTheme();

        printf("%sUnknown theme: %s%s\n", theme->error, argv[1], theme->reset);
        printf("Use 'theme list' to see available themes.\n");
        return;
    }

    saveTheme();

    /*
     * Clear the terminal so the previous background color doesn't
     * remain visible behind the new theme.
     */
    clearScreen();
    applyTheme();

    Theme* theme = getTheme();

    printf("%s%sTheme changed to %s.%s\n\n", theme->bold, theme->success, theme->name,
           theme->reset);

    /* The reset above also drops the background, so reapply the theme. */
    applyTheme();
}

Plugin themePlugin = {
    .name = "theme", .description = "Change the SwiftShell theme", .execute = theme_execute};
