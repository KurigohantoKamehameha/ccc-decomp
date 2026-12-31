// Mods: every folder in the mods folder holds files with the names and folders the game uses, such as pack/title.pak or
// cv/C01_010_001.at3. A folder named like a pack replaces single files in it: pack/title.pak/interface/title/msg.bin.
// A texture can also be a PNG picture, and a mod can also be a ZIP file (modding/unpack.h writes files to start from).
// Of two mods with the same file, the one that comes later in the alphabet counts.
#ifndef PORT_MODS_H
#define PORT_MODS_H

#include "../platform/platform.h"

#ifdef __cplusplus
extern "C" {
#endif

// The device name under which files.c opens what is found here
#define MODS_DEVICE "mods0:"

// The base is a folder of the data folder that every mod comes after, or 0.
void Mods_Start(const char *base);
// Whether some mod has this file, or parts of it.
int Mods_HasFile(const char *name);
// Whether only parts of this pack are replaced, and it was not put together yet.
int Mods_NeedsPack(const char *name);
// Puts a pack together from the original one and what the mods have for it.
void Mods_BuildPack(const char *name, const uint8_t *original, int size);

// Or -1 when no mod has this file as a whole and it was not put together
int64_t Mods_GetSize(const char *name);

// For files.c. A pack that was put together is in memory, everything else is a file. Returns 0 when there is no such file.
int Mods_Open(const char *name, PlatformFile **file, const uint8_t **memory, int64_t *size);
void Mods_CloseMemory(const uint8_t *memory);

#ifdef __cplusplus
}
#endif

#endif
