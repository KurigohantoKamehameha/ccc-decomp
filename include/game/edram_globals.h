#ifndef GAME_EDRAM_GLOBALS_H
#define GAME_EDRAM_GLOBALS_H

#include "game/ref.h"

#ifdef __cplusplus
extern "C" {
#endif
extern char g_EdramHeap[];
extern REF(char) g_EdramHeapBase;
#ifdef __cplusplus
}
#endif

#endif
