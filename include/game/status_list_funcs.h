#ifndef GAME_STATUS_LIST_FUNCS_H
#define GAME_STATUS_LIST_FUNCS_H

typedef struct FieldStatus FieldStatus;

#ifdef __cplusplus
extern "C" {
#endif
FieldStatus *StatusList_Add(int a, int id, int c, int flags);
void StatusList_Create(void);
void StatusList_Destroy(void);
int StatusList_GetFlags(void);
void StatusList_Remove(int status);
void StatusList_RemoveByKey(int arg0);
void StatusList_Update(void);
#ifdef __cplusplus
}
#endif

#endif
