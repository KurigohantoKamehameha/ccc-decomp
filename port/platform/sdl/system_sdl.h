// Paths of the folders, for what SDL itself writes into them.
#ifndef PORT_SYSTEM_SDL_H
#define PORT_SYSTEM_SDL_H

#include "../platform.h"

void System_GetPath(char *out, size_t size, PlatformFolder folder, const char *path);
void System_MakeParentFolder(const char *path);

// Where the messages of the program go: to log.txt in the folder of the saves, and on Windows to the terminal instead when there is one.
// The log of the last time becomes log-before.txt.
void System_StartLog(void);

#endif
