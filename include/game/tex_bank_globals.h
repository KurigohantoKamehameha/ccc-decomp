#ifndef GAME_TEX_BANK_GLOBALS_H
#define GAME_TEX_BANK_GLOBALS_H

#include "game/tex_bank.h"

#ifdef __cplusplus
extern "C" {
#endif
extern TexBankEntry g_TexBankEntries[0x80];
extern int g_TexBankSlots[0x400];
extern unsigned char g_UseEdramTextures;
#ifdef __cplusplus
}
#endif

#endif
