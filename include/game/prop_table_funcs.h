#ifndef GAME_PROP_TABLE_FUNCS_H
#define GAME_PROP_TABLE_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int PropTable_Create(int arg0, int arg1, int arg2, int arg3);
int PropTable_Get(int p0);
int PropTable_Load(int id, int slot, int a, int b);
void PropTable_SetModelLoop(int p0, int p1, int arg2, int arg3);
#ifdef __cplusplus
}
#endif

#endif
