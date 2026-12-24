#ifndef GAME_TEX_BANK_ENTRY_FUNCS_H
#define GAME_TEX_BANK_ENTRY_FUNCS_H

struct ActorTextures;
struct TexBankEntry;

extern "C" {
TexBankEntry *TexBankEntry_Ctor(TexBankEntry *texBankEntry);
void TexBankEntry_Reset(ActorTextures *actorTextures);
}

#endif
