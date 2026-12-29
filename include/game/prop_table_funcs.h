#ifndef GAME_PROP_TABLE_FUNCS_H
#define GAME_PROP_TABLE_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int PropTable_Create(int count);
void PropTable_Destroy(void);
int PropTable_Get(int p0);
int PropTable_Load(int id, int slot, int a, int b);
void PropTable_SetModelLoop(int p0, int p1);
#ifdef __cplusplus
}
#endif

#endif
