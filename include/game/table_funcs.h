#ifndef GAME_TABLE_FUNCS_H
#define GAME_TABLE_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
char *Table_GetRow(void *pArg, int i);
unsigned int Table_NewRowOrFail(int *param_1, unsigned int param_2, int param_3);
#ifdef __cplusplus
}
#endif

#endif
