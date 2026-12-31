// Lets the game load files of mods instead of its own.
#ifndef PORT_MOD_FILES_H
#define PORT_MOD_FILES_H

// The size of a file a mod replaces, or -1. A pack is put together here, for which the original one is read first.
long long ModFiles_GetSize(int binder, const char *name);
// Changes the name to the one under which the mod's file can be loaded without the archive. Returns 0 when there is none.
int ModFiles_GetPath(const char *name, char *path, unsigned int size);

#endif
