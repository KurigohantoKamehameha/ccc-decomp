#ifndef GAME_FIELD_MODEL_SLOT_FUNCS_H
#define GAME_FIELD_MODEL_SLOT_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
void *FieldModelSlot_Ctor(void *slot);
void FieldModelSlot_Dtor(Addr slot, int flags);
#ifdef __cplusplus
}
#endif

#endif
