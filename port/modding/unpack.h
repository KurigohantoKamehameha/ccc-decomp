// Writes the game's files in formats every program can open, for making mods: pictures as PNG, sounds as WAV, the rest as it is.
// Changed files go into the mods folder under the same names (psp/mods.h).
#ifndef PORT_UNPACK_H
#define PORT_UNPACK_H

typedef enum UnpackKind { UNPACK_PICTURES, UNPACK_MUSIC, UNPACK_VOICES, UNPACK_FILES, UNPACK_COUNT } UnpackKind;

// Writes one ZIP file into the folder for modding. Returns 0 when it worked, otherwise what to tell the player.
const char *Unpack_Run(UnpackKind kind);
// The kind with this name, or -1
int Unpack_FindKind(const char *name);

#endif
