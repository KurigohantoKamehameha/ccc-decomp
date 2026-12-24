#ifndef GAME_LAYOUT_MOB_FUNCS_H
#define GAME_LAYOUT_MOB_FUNCS_H

struct Mob;
struct MobPart;
struct Vec4;

extern "C" {
void LayoutMob_Draw(Mob *mob, float x, float y);
int LayoutMob_FindPart(Mob *mob, const char *name);
MobPart *LayoutMob_GetPart(Mob *mob, int part);
int LayoutMob_GetPartCount(Mob *mob);
int LayoutMob_GetPartImage(Mob *mob, int part, int *image);
MobPart *LayoutMob_GetPartNamed(Mob *mob, const char *name);
int LayoutMob_GetPartPosNamed(Mob *mob, int name, Vec4 *out);
void LayoutMob_SetLayer(Mob *mob, int p1);
void LayoutMob_SetPartNamed(Mob *mob, const char *name, const MobPart *task);
bool LayoutMob_ShowPart(Mob *mob, void *part, bool on);
void LayoutMob_ShowPartNamed(Mob *mob, int id, unsigned char on);
}

#endif
