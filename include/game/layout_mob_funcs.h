#ifndef GAME_LAYOUT_MOB_FUNCS_H
#define GAME_LAYOUT_MOB_FUNCS_H

#include "game/bool.h"

typedef struct Mob Mob;
typedef struct Vec4 Vec4;

#ifdef __cplusplus
extern "C" {
#endif
int LayoutMob_GetPartPosNamed(Mob *mob, int name, Vec4 *out);
void LayoutMob_SetLayer(Mob *mob, int layer);
#ifdef __cplusplus
bool LayoutMob_ShowPart(Mob *mob, void *part, bool shows);
bool LayoutMob_ShowPartNamed(Mob *mob, int name, bool shows);
}
#endif

#endif
