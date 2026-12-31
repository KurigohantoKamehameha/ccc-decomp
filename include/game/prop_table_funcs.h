#ifndef GAME_PROP_TABLE_FUNCS_H
#define GAME_PROP_TABLE_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
int PropTable_Create(int count);
void PropTable_Destroy(void);
FieldModel *PropTable_Get(int index);
int PropTable_Load(Addr name, int slot, int a, int b);
void PropTable_SetModelLoop(int index, int loop);
#ifdef __cplusplus
}
#endif

#endif
