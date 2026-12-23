#include "game/funcs.h"

typedef struct {
    int slot;
    char texture[0x14];
    int character;
    int kind;
} CharacterTexture;

extern char D_089AFC60[1], D_089AFC74[1], D_089AFC84[1], D_089AFC98[1];
extern void *Heap3_NewTagged(unsigned int, int);
extern const char *Chara_GetSlot(int);
extern int sprintf(char *, const char *, ...);
extern int TexPack_Load(const char *, void *, unsigned char);

CharacterTexture *Chara_LoadTextures(int character, int variant, int kind, int slot, unsigned char mode)
{
    char path[256];
    CharacterTexture *entry;
    if (mode) entry = Heap3_NewTagged(sizeof(CharacterTexture), 1);
    else entry = Mem_New(sizeof(CharacterTexture));
    entry->kind = kind;
    entry->character = character;
    entry->slot = slot;

    switch (kind) {
    case 2:
        if (variant >= 0) sprintf(path, D_089AFC60, Chara_GetSlot(character), variant);
        else sprintf(path, D_089AFC74, Chara_GetSlot(character));
        break;
    case 3:
        if (variant >= 0) sprintf(path, D_089AFC84, Chara_GetSlot(character), variant);
        else sprintf(path, D_089AFC98, Chara_GetSlot(character));
        break;
    }
    if (!TexPack_Load(path, entry->texture, mode)) {
        Mem_Free(entry);
        entry = 0;
    }
    return entry;
}
