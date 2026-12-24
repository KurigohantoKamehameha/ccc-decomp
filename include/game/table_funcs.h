#ifndef GAME_TABLE_FUNCS_H
#define GAME_TABLE_FUNCS_H

extern "C" {
char *Table_GetRow(void *pArg, int i);
unsigned int Table_NewRowOrFail(int *param_1, unsigned int param_2, int param_3);
}

#endif
