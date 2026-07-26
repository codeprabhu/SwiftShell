#ifndef THEME_H
#define THEME_H

typedef struct
{
    const char *name;

    const char *background;
    const char *foreground;

    const char *primary;
    const char *secondary;
    const char *accent;

    const char *success;
    const char *warning;
    const char *error;

    const char *bold;
    const char *italic;
    const char *underline;
    const char *reset;

} Theme;

extern Theme catppuccinTheme;
extern Theme draculaTheme;
extern Theme gruvboxTheme;
extern Theme nordTheme;
extern Theme monoTheme;

extern Theme *currentTheme;

void initTheme(void);

Theme *getTheme(void);

int setTheme(const char *name);
void applyTheme(void);
void resetTheme(void);
void listThemes(void);
void saveTheme(void);
void loadTheme(void);

#endif