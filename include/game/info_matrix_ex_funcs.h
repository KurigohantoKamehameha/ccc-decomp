#ifndef GAME_INFO_MATRIX_EX_FUNCS_H
#define GAME_INFO_MATRIX_EX_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"

typedef struct InfoMatrix InfoMatrix;
typedef struct MenuGroups MenuGroups;

#ifdef __cplusplus
extern "C" {
#endif
int InfoMatrixEx_GetResourceId(InfoMatrix *matrix, Addr chara);
int InfoMatrixEx_HasAvailableGroup(MenuGroups *groups, int id, int index);
int InfoMatrixEx_SelectAvailableGroup(MenuGroups *groups, int id, int index);
void InfoMatrixEx_SetCharacterImage(InfoMatrix *matrix, int image);
void InfoMatrixEx_UpdateIcons(InfoMatrix *matrix);
void InfoMatrixEx_UpdateSurface(InfoMatrix *matrix, void *chara);
#ifdef __cplusplus
bool InfoMatrixEx_IsMotionStop(InfoMatrix *matrix, int motion);
}
#endif

#endif
