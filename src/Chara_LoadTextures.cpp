#include "game/funcs.h"
struct Model;

extern "C" {
typedef struct CharacterTexture
{
    int slot;
    char texture[0x14];
    int character;
    int kind;
} CharacterTexture;

extern char s_chr_s_0004_d0_txb[1], s_chr_s_0004_txb[1], s_chr_s_0006_d0_txb[1], s_chr_s_0006_txb[1];
extern void *Heap3_NewTagged(unsigned int, int);
extern const char *Chara_GetSlot(int);
extern int sprintf(char *, const char *, ...);
extern int TexPack_Load(const char *, void *, unsigned char);

void *Chara_LoadTextures(int character, int variant, int kind, Model *slot, unsigned char mode)
{
    char path[256];
    CharacterTexture *entry;
    if (mode)
        entry = (CharacterTexture *)Heap3_NewTagged(sizeof(CharacterTexture), 1);
    else
        entry = (CharacterTexture *)Mem_New(sizeof(CharacterTexture));
    entry->kind = kind;
    entry->character = character;
    entry->slot = (int)slot;

    switch (kind) {
    case 2:
        if (variant >= 0)
            sprintf(path, s_chr_s_0004_d0_txb, Chara_GetSlot(character), variant);
        else
            sprintf(path, s_chr_s_0004_txb, Chara_GetSlot(character));
        break;
    case 3:
        if (variant >= 0)
            sprintf(path, s_chr_s_0006_d0_txb, Chara_GetSlot(character), variant);
        else
            sprintf(path, s_chr_s_0006_txb, Chara_GetSlot(character));
        break;
    }
    if (!TexPack_Load(path, entry->texture, mode)) {
        Mem_Free(entry);
        entry = 0;
    }
    return entry;
}
}
