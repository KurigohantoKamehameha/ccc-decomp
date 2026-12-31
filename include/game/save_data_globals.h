#ifndef GAME_SAVE_DATA_GLOBALS_H
#define GAME_SAVE_DATA_GLOBALS_H

#include "game/ref.h"

#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char g_IsClearData;
extern unsigned char g_NameShift;
extern unsigned char g_SaveKey[0x10];
extern unsigned char g_ExtraSaveKey[0x10];
extern REF(const char) g_SaveTitle;
extern REF(const char) g_ExtraSaveTitle;
extern const char g_SaveSlotNames[][20];
extern char D_08A1D03C[];
extern char D_08A1D090[];
#ifdef __cplusplus
}
#endif

#endif
