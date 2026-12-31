#ifndef GAME_SLOT_FUNCS_H
#define GAME_SLOT_FUNCS_H

#include "game/addr.h"

typedef struct Item Item;

#ifdef __cplusplus
extern "C" {
#endif
void Slot_ClearNoFail_089498A8(Item *item);
void Slot_ClearNoFail_08955060(void *slot);
void Slot_StopById(Addr id);
#ifdef __cplusplus
}
#endif

#endif
