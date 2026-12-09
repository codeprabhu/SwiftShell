#include "spotify_service.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void downloadAlbumCover(const char* url)
{
    char command[2048];

    snprintf(command, sizeof(command), "curl -L -s \"%s\" -o /tmp/swiftshell_cover.jpg", url);
    system(command);
}

static int runCommand(const char* command, char* output, size_t size)
{
    FILE* fp = popen(command, "r");
    if (fp == NULL)
        return -1;
    output[0] = '\0';
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), fp)) {
        if (strlen(output) + strlen(buffer) + 1 >= size)
            break;
        strcat(output, buffer);
    }
    pclose(fp);
    return 0;
}

int getCurrentTrack(SpotifyTrack* track)
{
    char output[2048];
    if (runCommand("sh -c 'playerctl metadata --format "
                   "\"{{title}}\n{{artist}}\n{{album}}\n{{mpris:length}}\n{{mpris:artUrl}}\"; "
                   "playerctl status; playerctl position'",
                   output, sizeof(output)) != 0)
        return -1;
    if (strlen(output) == 0)
        return -1;

    /* Destination fields, in the exact order the command emits them. */
    struct Field
    {
        char* dest;
        size_t size;
    };

    struct Field fields[] = {
        {track->title, sizeof(track->title)},   {track->artist, sizeof(track->artist)},
        {track->album, sizeof(track->album)},   {NULL, 0},
        {track->artUrl, sizeof(track->artUrl)}, {track->status, sizeof(track->status)}};

    char* line = strtok(output, "\n");

    for (size_t i = 0; i < sizeof(fields) / sizeof(fields[0]); i++) {
        if (line == NULL)
            return -1;

        if (fields[i].dest == NULL) {
            track->length = atoi(line) / 1000000;
        } else {
            snprintf(fields[i].dest, fields[i].size, "%s", line);
        }

        line = strtok(NULL, "\n");
    }

    if (line == NULL)
        return -1;

    track->position = (int) atof(line);

    return 0;
}

void playPause()
{
    system("playerctl play-pause");
}

void nextTrack()
{
    system("playerctl next");
}

void previousTrack()
{
    system("playerctl previous");
}
