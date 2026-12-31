#ifndef GAME_EQUIP_GLOBALS_H
#define GAME_EQUIP_GLOBALS_H

#include "game/ref.h"
#include "game/asset_buffer.h"
#include "game/vec.h"

typedef struct EquipTable EquipTable;

#ifdef __cplusplus
extern "C" {
#endif
extern Vec2 g_EquipDetailTextSize;
extern int g_EquipDigitImages[10];
extern int g_EquipPackRequested;
extern REF(const char) g_EquipSlotEmptyText;
extern REF(EquipTable) g_EquipTable;
extern AssetBuffer g_EquipText;
#ifdef __cplusplus
}
#endif

#endif
