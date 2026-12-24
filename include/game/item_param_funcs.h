#ifndef GAME_ITEM_PARAM_FUNCS_H
#define GAME_ITEM_PARAM_FUNCS_H

extern "C" {
char *ItemParam_FindData(int kind, int id);
int ItemParam_IndexOf(int kind, int id);
void ItemParam_Load(void);
}

#endif
