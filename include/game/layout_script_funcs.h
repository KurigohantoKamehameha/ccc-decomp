#ifndef GAME_LAYOUT_SCRIPT_FUNCS_H
#define GAME_LAYOUT_SCRIPT_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"

typedef struct Layout Layout;

#ifdef __cplusplus
extern "C" {
#endif
int LayoutScript_GetPartPriority(Addr script, Addr part);
int LayoutScript_GetPartPriorityNamed(Layout *script, Addr name);
void LayoutScript_SetLayer(void *scriptArg, int p1, int unused);
void LayoutScript_SetPartPriority(Addr script, Addr part, int priority);
void LayoutScript_SetPartPriorityNamed(Layout *script, Addr name, int priority);
void LayoutScript_ShowPartNamed(Layout *script, Addr id, bool on);
#ifdef __cplusplus
bool LayoutScript_ShowPart(void *script, void *part, bool on);
}
#endif

#endif
