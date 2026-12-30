#ifndef GAME_LAYOUT_SCRIPT_FUNCS_H
#define GAME_LAYOUT_SCRIPT_FUNCS_H

#include "game/bool.h"

typedef struct Layout Layout;

#ifdef __cplusplus
extern "C" {
#endif
int LayoutScript_GetPartPriority(int script, int part);
int LayoutScript_GetPartPriorityNamed(Layout *script, int name);
void LayoutScript_SetLayer(void *scriptArg, int p1, int unused);
void LayoutScript_SetPartPriority(int script, int part, int priority);
void LayoutScript_SetPartPriorityNamed(Layout *script, int name, int priority);
void LayoutScript_ShowPartNamed(Layout *script, int id, bool on);
#ifdef __cplusplus
bool LayoutScript_ShowPart(void *script, void *part, bool on);
}
#endif

#endif
