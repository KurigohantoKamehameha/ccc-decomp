#ifndef GAME_LAYOUT_MOB_FUNCS_H
#define GAME_LAYOUT_MOB_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"

typedef struct Mob Mob;
typedef struct Vec4 Vec4;

#ifdef __cplusplus
extern "C" {
#endif
int LayoutMob_GetPartPosNamed(Mob *mob, Addr name, Vec4 *out);
void LayoutMob_SetLayer(Mob *mob, int layer);
#ifdef __cplusplus
bool LayoutMob_ShowPart(Mob *mob, void *part, bool shows);
bool LayoutMob_ShowPartNamed(Mob *mob, Addr name, bool shows);
}
#endif

#endif
