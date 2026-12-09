#include "spotify_app.h"

#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "../include/app.h"
#include "../src/services/terminal/terminal.h"
#include "dashboard/dashboard.h"
#include "services/spotify_service.h"

void startSpotify()
{
    SpotifyTrack track;
    char lastSong[256] = "";

    enableRawMode();

    int running = 1;

    while (running) {
        if (getCurrentTrack(&track) != 0) {
            usleep(100000);
            continue;
        }

        if (strcmp(lastSong, track.title) != 0) {
            snprintf(lastSong, sizeof(lastSong), "%s", track.title);
            downloadAlbumCover(track.artUrl);
        }
        renderedDashboard(&track);
        if (keyPressed()) {
            char key = readKey();
            switch (key) {
                case 'q':
                case 'Q':
                    running = 0;
                    break;

                case 'p':
                case 'P':
                    playPause();
                    break;

                case 'n':
                case 'N':
                    nextTrack();
                    break;

                case 'b':
                case 'B':
                    previousTrack();
                    break;
            }
        }
        usleep(100000);
    }
    disableRawMode();
}

App spotifyApp = {
    .name = "spotify", .description = "Interactive Spotify client", .run = startSpotify};
