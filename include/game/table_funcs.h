#ifndef GAME_TABLE_FUNCS_H
#define GAME_TABLE_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
char *Table_GetRow(void *table, int index);
unsigned int Table_NewRowOrFail(int *table, unsigned int index, int count);
#ifdef __cplusplus
}
#endif

#endif
