// The window of the installation. It looks the same on every system, because it draws everything itself.
#ifndef PORT_SETUP_H
#define PORT_SETUP_H

// Asks for everything until the game is installed. A file that was dropped on the program can come along. Returns 0 when the player
// closes the window.
int Setup_Run(const char *file);
// For work that takes long. Returns 0 when the player cancels it. Texts of this and the next ones are in texts.c in both languages.
int Setup_ShowProgress(const char *text, int percent);
// Shows a text with one or two answers. Returns 0 for the first, 1 for the second and -1 when the player closes the window.
int Setup_Ask(const char *title, const char *text, const char *first, const char *second);

#endif
