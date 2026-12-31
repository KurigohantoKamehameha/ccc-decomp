// Texture packs made for PPSSPP: a ZIP file as it was downloaded, or a folder, with a list of pictures in textures.ini.
#ifndef PORT_PACK_H
#define PORT_PACK_H

#include "texture.h"

typedef struct PackPicture PackPicture;

// The name of a pack in the mods folder, where it is looked for without a path
#define PACK_FILE "textures.zip"

// Without a path it looks into the mods folder. Returns 0 when there is no usable pack.
int Pack_Open(const char *path);
int Pack_IsOpen(void);
// Whether the file is a ZIP file with a pack in it. Only before Pack_Open.
int Pack_Check(const char *path);
// The picture that replaces the texture the registers describe, or 0. Other threads work on it until Pack_Finish.
PackPicture *Pack_Find(const Level *level, int *width, int *height);
// Waits for the picture and returns its pixels, to be given back with free.
uint32_t *Pack_Finish(PackPicture *picture);

#endif
