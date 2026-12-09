#include "ascii_service.h"

#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include "ascii_convert.h"
#include "ascii_formatter.h"
#include "ascii_image.h"
#include "ascii_resize.h"

#define DEFAULT_TERMINAL_WIDTH 80

int getTerminalWidth()
{
    struct winsize ws;

    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) != 0 || ws.ws_col <= 0)
        return DEFAULT_TERMINAL_WIDTH;

    return ws.ws_col;
}

int asciiImage(const char* filename, int width)
{
    Image image;
    if (loadImage(filename, &image) != 0)
        return -1;
    if (width <= 0)
        width = getTerminalWidth() - 4;

    Image resized = resizeImage(&image, width);

    if (resized.pixels == NULL) {
        freeImage(&image);
        return -1;
    }

    char* ascii = convertImageToAscii(&resized);
    if (ascii == NULL) {
        freeResizedImage(&resized);
        freeImage(&image);
        return -1;
    }
    printAsciiImage(&resized, ascii);
    free(ascii);
    freeResizedImage(&resized);
    freeImage(&image);
    return 0;
}
