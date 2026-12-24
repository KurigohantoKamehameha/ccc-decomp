#ifndef GAME_CHAR_TABLE_FUNCS_H
#define GAME_CHAR_TABLE_FUNCS_H

typedef struct CharTable CharTable;

#ifdef __cplusplus
extern "C" {
#endif
void CharTable_Clear(CharTable *charTable);
void CharTable_ClearRow(CharTable *charTable, unsigned int i);
void *CharTable_Ctor(void *arg0);
void CharTable_Dtor(CharTable *charTable, int f);
int CharTable_FindSlot(void *arg0, unsigned int arg1, unsigned int arg2);
int CharTable_Get(int p0, char **p1Arg, int p2, int p3);
int CharTable_GetRowCount(CharTable *charTable);
int CharTable_GetRowLength(void *arg0, unsigned int arg1);
int CharTable_GetSlot(void *arg0, unsigned int arg1, unsigned int arg2);
int CharTable_Init(CharTable *charTable, unsigned int n);
int CharTable_Set(int p0, char **p1Arg, int p2, int p3);
#ifdef __cplusplus
}
#endif

#endif
