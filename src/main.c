#include "../include/shell.h"
#include "theme.h"

int main()
{
    loadTheme();
    applyTheme();

    startShell();

    resetTheme();

    return 0;
}