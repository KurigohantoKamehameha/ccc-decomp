#ifndef GAME_INFO_MATRIX_GROUPS_FUNCS_H
#define GAME_INFO_MATRIX_GROUPS_FUNCS_H

#include "game/addr.h"

typedef struct MenuGroups MenuGroups;

#ifdef __cplusplus
extern "C" {
#endif
void *InfoMatrixGroups_Ctor(void *arg0);
void InfoMatrixGroups_Dtor(Addr groups, int mode);
void InfoMatrixGroups_MarkSeen(MenuGroups *menuGroups);
void InfoMatrixGroups_Setup(MenuGroups *g, int *heads, int *table, Addr chara);
#ifdef __cplusplus
}
#endif

#endif
