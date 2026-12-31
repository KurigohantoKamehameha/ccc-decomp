#ifndef GAME_HEAP_GLOBALS_H
#define GAME_HEAP_GLOBALS_H

#include "game/ref.h"

#ifdef __cplusplus
extern "C" {
#endif
extern char g_HeapCri[];
extern char g_HeapGame[];
extern char g_HeapMaster[];
extern char g_HeapNewWork[];
extern char g_HeapServant[];
extern char g_HeapSound[];
extern char g_HeapSystem[];
extern REF(char) g_EffectWorkMemory;
#ifdef __cplusplus
}
#endif

#endif
