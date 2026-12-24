#include "game/chara_funcs.h"
#include "game/heap3_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/tex_pack_funcs.h"

extern "C" {
typedef struct CharacterTexture
{
    int slot;
    char texture[0x14];
    int character;
    int kind;
} CharacterTexture;

extern char s_chr_s_0004_d0_txb[1], s_chr_s_0004_txb[1], s_chr_s_0006_d0_txb[1], s_chr_s_0006_txb[1];
extern const char *Chara_GetSlot(int);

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
    if (!TexPack_Load(path, (ActorTextures *)entry->texture, mode)) {
        Mem_Free(entry);
        entry = 0;
    }
    return entry;
}
}
