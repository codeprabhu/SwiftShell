#include "notes_plugin.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

static const char* pathParts[] = {".local", ".local/share", ".local/share/swiftshell"};

static int getNotesPath(char* path, size_t size)
{
    const char* home = getenv("HOME");

    if (home == NULL)
        return -1;

    for (size_t i = 0; i < sizeof(pathParts) / sizeof(pathParts[0]); i++) {
        char dir[PATH_MAX];
        snprintf(dir, sizeof(dir), "%s/%s", home, pathParts[i]);
        mkdir(dir, 0755);
    }

    snprintf(path, size, "%s/.local/share/swiftshell/notes.txt", home);

    return 0;
}

static void addNote(int argc, char** argv)
{
    char path[PATH_MAX];

    if (getNotesPath(path, sizeof(path)) != 0) {
        printf("Failed to determine notes path\n");
        return;
    }

    FILE* file = fopen(path, "a");

    if (file == NULL) {
        printf("Failed to open notes file\n");
        return;
    }

    for (int i = 2; i < argc; i++)
        fprintf(file, "%s ", argv[i]);

    fprintf(file, "\n");
    fclose(file);

    printf("Note added successfully\n");
}

static void clearNotes(int argc, char** argv)
{
    (void) argc;
    (void) argv;
    char path[PATH_MAX];

    if (getNotesPath(path, sizeof(path)) != 0) {
        printf("Failed to determine notes path\n");
        return;
    }

    FILE* file = fopen(path, "w");

    if (file == NULL) {
        printf("Failed to clear notes\n");
        return;
    }

    fclose(file);

    printf("All notes cleared\n");
}

static void listNotes(int argc, char** argv)
{
    (void) argc;
    (void) argv;
    char path[PATH_MAX];

    if (getNotesPath(path, sizeof(path)) != 0) {
        printf("Failed to determine notes path\n");
        return;
    }

    FILE* file = fopen(path, "r");

    if (file == NULL) {
        printf("No notes found\n");
        return;
    }

    char buffer[1024];
    int noteNumber = 1;

    while (fgets(buffer, sizeof(buffer), file))
        printf("%d. %s", noteNumber++, buffer);

    fclose(file);
}

static const struct
{
    const char* name;
    void (*handler)(int, char**);
} commands[] = {{"add", addNote}, {"list", listNotes}, {"clear", clearNotes}};

void notes_execute(int argc, char** argv)
{
    if (argc < 2) {
        printf("Usage:\n");
        printf("  notes add <text>\n");
        printf("  notes list\n");
        printf("  notes clear\n");
        return;
    }

    size_t count = sizeof(commands) / sizeof(commands[0]);

    for (size_t i = 0; i < count; i++) {
        if (strcmp(argv[1], commands[i].name) == 0) {
            commands[i].handler(argc, argv);
            return;
        }
    }

    printf("Note command %s unknown\n", argv[1]);
}

Plugin notesPlugin = {.name = "notes", .description = "Note Manager", .execute = notes_execute};
