#ifndef GAME_STATUS_LIST_FUNCS_H
#define GAME_STATUS_LIST_FUNCS_H

typedef struct FieldStatus FieldStatus;

#ifdef __cplusplus
extern "C" {
#endif
FieldStatus *StatusList_Add(int a, int id, int c, int d);
void StatusList_Create(int arg0, int arg1, int arg2, int arg3);
void StatusList_Destroy(int arg0, int arg1, int arg2, int arg3);
int StatusList_GetFlags(int arg0, int arg1, int arg2, int arg3);
int StatusList_Remove(int p0);
void StatusList_RemoveByKey(int arg0, int arg1, int arg2, int arg3);
void StatusList_Update(int arg0, int arg1, int arg2, int arg3);
#ifdef __cplusplus
}
#endif

#endif
