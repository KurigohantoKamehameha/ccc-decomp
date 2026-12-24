#ifndef GAME_LAYOUT_SCRIPT_FUNCS_H
#define GAME_LAYOUT_SCRIPT_FUNCS_H

struct Layout;
struct MobPart;
struct Script;

extern "C" {
int LayoutScript_FindPart(Script *script, const char *name);
MobPart *LayoutScript_GetPart(Script *script, int part);
int LayoutScript_GetPartCount(Script *script);
int LayoutScript_GetPartPriority(int p0, int p1);
int LayoutScript_GetPartPriorityNamed(Layout *script, int name, int c, int d);
void LayoutScript_SetLayer(void *p0Arg, int p1, int arg2);
void LayoutScript_SetPartPriority(int p0, int p1, int p2);
void LayoutScript_SetPartPriorityNamed(Layout *script, int name, int c);
bool LayoutScript_ShowPart(void *script, void *part, bool on);
void LayoutScript_ShowPartNamed(Layout *script, int id, unsigned char on);
}

#endif
