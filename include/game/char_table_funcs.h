#ifndef GAME_CHAR_TABLE_FUNCS_H
#define GAME_CHAR_TABLE_FUNCS_H

typedef struct CharTable CharTable;

#ifdef __cplusplus
extern "C" {
#endif
void CharTable_Clear(CharTable *charTable);
void CharTable_ClearRow(CharTable *charTable, unsigned int i);
void *CharTable_Ctor(void *charTablePtr);
void CharTable_Dtor(CharTable *charTable, int flag);
int CharTable_FindSlot(void *charTable, unsigned int row, unsigned int col);
int CharTable_Get(int charTable, char **out, int row, int col);
int CharTable_GetRowCount(CharTable *charTable);
int CharTable_GetRowLength(void *charTable, unsigned int row);
int CharTable_GetSlot(void *charTable, unsigned int row, unsigned int col);
int CharTable_Init(CharTable *charTable, unsigned int count);
int CharTable_Set(int charTable, char **value, int row, int col);
#ifdef __cplusplus
}
#endif

#endif
