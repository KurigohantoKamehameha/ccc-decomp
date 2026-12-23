#ifndef GAME_LAYOUT_FUNCS_H
#define GAME_LAYOUT_FUNCS_H

#include "game/layout.h"
#include "game/script_state.h"
#include "game/mob_part.h"

typedef struct LayoutRes {
    int id;
    int count;
    int *used;
    Script *scripts;
    void *f10;
    int *vars;
} LayoutRes;

#ifdef __cplusplus
extern "C" {
#endif

#ifdef LAYOUT_BOOL
bool Layout_ShowPart(Layout *l, int part, bool show);
bool func_088B6DB4(Layout *l, int part, unsigned char show);
bool func_088B9A04(Layout *l, int id, int packId);
bool func_088B9A70(Layout *l, Script *script, int packId);
#else
unsigned char Layout_ShowPart(Layout *l, int part, unsigned char show);
unsigned char func_088B6DB4(Layout *l, int part, unsigned char show);
unsigned char func_088B9A04(Layout *l, int id, int packId);
unsigned char func_088B9A70(Layout *l, Script *script, int packId);
#endif

int Mob_GetFlags(Mob *mob);
int Mob_Delete(Mob *mob);
void Mob_SetTime(Mob *mob, int time);
void Mob_Draw(Script *script, float x, float y, int a);
void Mob_SetFrame(Script *script, int frame);
void Mob_SetPartFrame(Script *script, int part, int frame);
void Mob_SetPartFlags(Script *script, int flags);
void Mob_ClearPartFlags(Script *script, int flags);
void Mob_SetPriority(Script *script, int priority);
void Mob_NegatePriorities(Script *script);
void Mob_RestorePriorities(Script *script);
void Mob_SetPartPriority(Script *script, int part, int priority);
int Mob_GetPartPriority(Script *script, int part);
int Mob_GetPartCount(Script *script);
void Mob_GetPartPos(Script *script, int part, void *pos);
void Mob_SetPartPos(Script *script, int part, const void *pos);
void Mob_SetPartOffset(Script *script, int part, const void *offset);
void Mob_SetPartImage(Script *script, int part, int index, int image);
int Mob_GetPartImage(Script *script, int part, int index);
int Mob_FindPart(Script *script, const char *name);
LayoutColor Mob_GetPartColor(Script *script, int part);
void Mob_SetPartColor(Script *script, int part, LayoutColor color);
int LayoutRes_ReturnCopy(int id, Script *copy);
Script *LayoutRes_Get(int id, int shared);
LayoutRes *LayoutRes_Find(int id);
int Mob_CreateVars(LayoutRes *res);
void Mob_SetVar(LayoutRes *res, int var, int value);
Mob *Mob_CreateOrFail(int slots, Script *script, int cap, unsigned int flags, void *source);
int Mob_Play(Mob *mob, int anim, int slot, int loop);
void Mob_Update(Mob *mob);
void Mob_UpdateOwnerParts(Mob *mob);
int Mob_ResetPartMatrix(Script *script, int part);
int Mob_GetPartMatrix(Script *script, int part, float **mtx);
int Mob_SetPartMatrix(Script *script, int part, const float *mtx);
void Mob_SetPartScale(Script *script, int part, const Vec2A *scale);
void Mob_MoveRootParts(Script *script, const Vec3A *offset);

Layout *Layout_Init(Layout *l);
void Layout_Delete(Layout *l, int flags);
int Layout_Release(Layout *l);
void Layout_Draw(Layout *l);
void Layout_Update(Layout *l);
void Layout_Setup(Layout *l, int id, int packId, int bank, unsigned char reset, unsigned char shared);
void Layout_DrawText(Layout *l, const Vec2 *pos, const Vec2 *size, const char *text, unsigned int color, int limit, unsigned int priority);
void Layout_PlayMotion(Layout *l, int motion, unsigned char restart, unsigned char loop);
void Layout_TryPlayMotion(Layout *l, int motion, unsigned char restart, unsigned char loop);
int Layout_IsMotionStop(Layout *l);
int Layout_IsMotionStopAt(Layout *l, int motion);
void Layout_ShowPartNamed(Layout *l, const char *name, unsigned char show);
int Layout_SetPart(Layout *l, int part, int image);
int Layout_SetPartNamed(Layout *l, const char *name, int image);
void Layout_GetPartPos(Layout *l, int part, Vec2 *pos);
void Layout_ResetParts(Layout *l);
LayoutColor Layout_GetPartColor(Layout *l, int part);
LayoutColor Layout_GetPartColorNamed(Layout *l, const char *name);
void Layout_SetPartColor(Layout *l, int part, LayoutColor color);
void Layout_SetPartAlpha(Layout *l, int part, LayoutColor alpha);
void Layout_SetFlags(Layout *l, unsigned int flags);
void Layout_ClearFlags(Layout *l, unsigned int flags);
int Layout_FindPart(Layout *l, const char *name);
MobPart *Layout_GetPart(Layout *l, int part);

int func_088B6A88(Layout *l, int bank);
int func_088B6C24(Layout *l);
int func_088B6C50(Layout *l, int motion);
int func_088B6CEC(Layout *l);
int func_088B6D18(Layout *l);
void func_088B6D34(Layout *l);
void func_088B6D5C(Layout *l);
void func_088B6D84(Layout *l, int step);
void func_088B6D98(Layout *l);
void func_088B6E48(Layout *l, const char *name, unsigned char show);
int func_088B6FB0(Layout *l, int part, int image, int index);
int func_088B700C(Layout *l, const char *name, int image, int index);
int func_088B705C(Layout *l, int part);
int func_088B70A8(Layout *l, const char *name);
int func_088B70D8(Layout *l, int part, int image);
int func_088B7120(Layout *l, const char *name, int image);
int func_088B7160(Layout *l, int part, int *image);
int func_088B71A4(Layout *l, const char *name, int *image);
int func_088B71E4(Layout *l, int part, const Vec2 *offset);
int func_088B7218(Layout *l, const char *name, const Vec2 *offset);
int func_088B7278(Layout *l, int part, const Vec3W *offset);
int func_088B7334(Layout *l, const char *name, Vec3W *offset);
int func_088B7374(Layout *l, int part, Vec3W *offset);
void func_088B73E8(Layout *l, const char *name);
void func_088B7418(Layout *l, int part);
void func_088B7470(Layout *l, const Vec2 *offset);
void func_088B74E4(Layout *l, int part, unsigned int flags);
void func_088B758C(Layout *l, const char *name, unsigned int flags);
void func_088B75CC(Layout *l, int part, unsigned int flags);
int func_088B7680(Layout *l, int part, unsigned int flags);
void func_088B76D0(Layout *l, int part, Vec4 *pos);
void func_088B7708(Layout *l, int part, Vec4 *pos);
void func_088B779C(Layout *l, int part, const Vec2 *pos);
void func_088B77D0(Layout *l, int part, const Vec4 *pos);
void func_088B7804(Layout *l, int first, int second);
void func_088B7868(Layout *l, int first, int second);
void func_088B78D0(Layout *l, int first, int second);
void func_088B7A2C(Layout *l, const char *name, LayoutColor color);
void func_088B7A6C(Layout *l, int part, LayoutColor rgb);
void func_088B7AE0(Layout *l, const char *name, LayoutColor rgb);
void func_088B7B88(Layout *l, const char *name, LayoutColor alpha);
void func_088B7BC8(Layout *l, int part, LayoutColor alpha);
void func_088B7C64(Layout *l, int part, LayoutColor target);
LayoutColor func_088B7CF0(Layout *l, int part);
void func_088B7D88(Layout *l, int part, LayoutColor target);
void func_088B7E14(Layout *l, const char *name, LayoutColor target);
void func_088B7E54(Layout *l, int part);
void func_088B7E9C(Layout *l, const char *name);
void func_088B7ECC(Layout *l, int part, int step);
void func_088B7F20(Layout *l, const char *name, int step);
void func_088B7F60(Layout *l, float fade, float step);
void func_088B7FF8(Layout *l);
int func_088B8044(Layout *l);
void func_088B8064(Layout *l, int part, const Vec2A *scale);
void func_088B8108(Layout *l, int part, int priority);
void func_088B8148(Layout *l, const char *name, int priority);
int func_088B8188(Layout *l, int part);
int func_088B81C8(Layout *l, const char *name);
void func_088B81F8(Layout *l, int layer);
int func_088B8228(Layout *l);
void func_088B8540(Layout *l, const Vec2 *pos, const Vec2 *size, const char *text, int fontSize, unsigned int color, int limit, unsigned int priority);
void func_088B8670(Layout *l, const Vec2 *pos, const Vec2 *size, const char *text, int wrapWidth, int lineHeight, int lineCount, int fontSize, unsigned int color, int limit, unsigned int priority);
int func_088B8838(Layout *l, unsigned int flags);
void func_088B8848(Layout *l, int priority);
void func_088B887C(Layout *l);
void func_088B88A4(Layout *l);
LayoutPart *func_088B88CC(Layout *l, int part);
int func_088B8908(Layout *l, const char *name);
Script *func_088B8990(Layout *l);
Script *func_088B89AC(Layout *l);
Mob *func_088B8A1C(Layout *l);
LayoutPart *func_088B8A24(Layout *l, int part);
LayoutBind *func_088B8A60(Layout *l);
void func_088B8AD0(Layout *l, LayoutBind *bind);
void func_088B8B88(Layout *l, LayoutBind *bind);
void func_088B8C40(Layout *l, LayoutBind *bind);
void func_088B8E50(Layout *l, LayoutBind *bind);
void func_088B6AA4(Layout *l, int var, int value);
int func_088B988C(int id);
Script *func_088B9964(int id, int bank, unsigned char reset, unsigned char copy);
int func_088B9AD8(Layout *l);
void func_088B9B28(Layout *l, int id);
int func_088B9B60(Layout *l, int bank);
int func_088B9BB0(Layout *l, int part, int image);
int func_088B9C38(Layout *l, int part, int image, int index);
void func_088B9D74(Layout *l, int part, int image);
int func_088B9CD0(Mob *mob, int part, int *image);
void func_088B9D30(Mob *mob, float x, float y);
int func_088B9DB0(Mob *mob);
int func_088B9DE4(Script *script);
int func_088B9E00(Mob *mob, const char *name);
int func_088B9E44(Script *script, const char *name);
MobPart *func_088B9E60(Mob *mob, int part);
MobPart *func_088B9EDC(Script *script, int part);
MobPart *Layout_FindPartPtr(Mob *mob, const char *name);
void func_088B9FDC(Mob *mob, const char *name, const MobPart *task);
LayoutColor func_088BA054(Mob *mob, const char *name);
void func_088BA0BC(Mob *mob, const char *name, LayoutColor color);

#ifdef __cplusplus
}
#endif

#endif
