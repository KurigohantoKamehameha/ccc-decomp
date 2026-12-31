#ifndef GAME_TREASURE_GLOBALS_H
#define GAME_TREASURE_GLOBALS_H

#include "game/ref.h"

typedef struct TreasureEntry TreasureEntry;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(TreasureEntry) g_TreasureTable;
#ifdef __cplusplus
}
#endif

#endif
