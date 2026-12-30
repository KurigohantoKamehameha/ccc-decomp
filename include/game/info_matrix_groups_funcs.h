#ifndef GAME_INFO_MATRIX_GROUPS_FUNCS_H
#define GAME_INFO_MATRIX_GROUPS_FUNCS_H

typedef struct MenuGroups MenuGroups;

#ifdef __cplusplus
extern "C" {
#endif
void *InfoMatrixGroups_Ctor(void *arg0);
void InfoMatrixGroups_Dtor(int groups, int mode);
void InfoMatrixGroups_MarkSeen(MenuGroups *menuGroups);
void InfoMatrixGroups_Setup(MenuGroups *g, int *heads, int *table, int chara);
#ifdef __cplusplus
}
#endif

#endif
