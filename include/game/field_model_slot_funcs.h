#ifndef GAME_FIELD_MODEL_SLOT_FUNCS_H
#define GAME_FIELD_MODEL_SLOT_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void *FieldModelSlot_Ctor(void *slot);
void FieldModelSlot_Dtor(int slot, int flags);
#ifdef __cplusplus
}
#endif

#endif
