// Paths of the folders, for what SDL itself writes into them.
#ifndef PORT_SYSTEM_SDL_H
#define PORT_SYSTEM_SDL_H

#include "../platform.h"

void System_GetPath(char *out, size_t size, PlatformFolder folder, const char *path);
void System_MakeParentFolder(const char *path);

#endif
