#ifndef GAME_TEX_BANK_ENTRY_FUNCS_H
#define GAME_TEX_BANK_ENTRY_FUNCS_H

typedef struct ActorTextures ActorTextures;
typedef struct TexBankEntry TexBankEntry;

#ifdef __cplusplus
extern "C" {
#endif
TexBankEntry *TexBankEntry_Ctor(TexBankEntry *texBankEntry);
void TexBankEntry_Reset(ActorTextures *actorTextures);
#ifdef __cplusplus
}
#endif

#endif
