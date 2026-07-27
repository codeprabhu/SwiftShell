#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "notes_plugin.h"
#include <linux/limits.h>

static int getNotesPath(char* path, size_t size)
{
    const char* home = getenv("HOME");

    if(home == NULL)
        return -1;

    char localDir[PATH_MAX];
    char shareDir[PATH_MAX];
    char swiftDir[PATH_MAX];

    snprintf(localDir, sizeof(localDir),
             "%s/.local", home);

    snprintf(shareDir, sizeof(shareDir),
             "%s/.local/share", home);

    snprintf(swiftDir, sizeof(swiftDir),
             "%s/.local/share/swiftshell", home);

    mkdir(localDir, 0755);
    mkdir(shareDir, 0755);
    mkdir(swiftDir, 0755);

    snprintf(path, size,
             "%s/.local/share/swiftshell/notes.txt",
             home);

    return 0;
}

void addNote(int argc, char** argv)
{
    char path[PATH_MAX];

    if(getNotesPath(path, sizeof(path)) != 0)
    {
        printf("Failed to determine notes path\n");
        return;
    }

    FILE* file = fopen(path, "a");

    if(file == NULL)
    {
        printf("Failed to open notes file\n");
        return;
    }

    for(int i = 2; i < argc; i++)
        fprintf(file, "%s ", argv[i]);

    fprintf(file, "\n");
    fclose(file);

    printf("Note added successfully\n");
}

void clearNotes()
{
    char path[PATH_MAX];

    if(getNotesPath(path, sizeof(path)) != 0)
    {
        printf("Failed to determine notes path\n");
        return;
    }

    FILE* file = fopen(path, "w");

    if(file == NULL)
    {
        printf("Failed to clear notes\n");
        return;
    }

    fclose(file);

    printf("All notes cleared\n");
}

void listNotes()
{
    char path[PATH_MAX];

    if(getNotesPath(path, sizeof(path)) != 0)
    {
        printf("Failed to determine notes path\n");
        return;
    }

    FILE* file = fopen(path, "r");

    if(file == NULL)
    {
        printf("No notes found\n");
        return;
    }

    char buffer[1024];
    int noteNumber = 1;

    while(fgets(buffer, sizeof(buffer), file))
        printf("%d. %s", noteNumber++, buffer);

    fclose(file);
}

void notes_execute(int argc, char** argv)
{
    if(argc < 2)
    {
        printf("Usage:\n");
        printf("  notes add <text>\n");
        printf("  notes list\n");
        printf("  notes clear\n");
        return;
    }

    if(strcmp(argv[1], "add") == 0)
        addNote(argc, argv);

    else if(strcmp(argv[1], "list") == 0)
        listNotes();

    else if(strcmp(argv[1], "clear") == 0)
        clearNotes();

    else
        printf("Note command %s unknown\n", argv[1]);
}

Plugin notesPlugin =
{
    .name = "notes",
    .description = "Note Manager",
    .execute = notes_execute
};