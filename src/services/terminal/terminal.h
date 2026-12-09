#ifndef TERMINAL_H
#define TERMINAL_H

/* Raw-mode keyboard input shared by every interactive app and plugin. */

void enableRawMode();
void disableRawMode();

int keyPressed();
char readKey();

/* Clears the screen and homes the cursor. */
void clearScreen();

#endif