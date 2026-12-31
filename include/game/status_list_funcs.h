#ifndef GAME_STATUS_LIST_FUNCS_H
#define GAME_STATUS_LIST_FUNCS_H

#include "game/addr.h"

typedef struct FieldStatus FieldStatus;

#ifdef __cplusplus
extern "C" {
#endif
FieldStatus *StatusList_Add(Addr a, int id, Addr c, int flags);
void StatusList_Create(void);
void StatusList_Destroy(void);
int StatusList_GetFlags(void);
void StatusList_Remove(Addr status);
void StatusList_RemoveByKey(int arg0);
void StatusList_Update(void);
#ifdef __cplusplus
}
#endif

#endif
