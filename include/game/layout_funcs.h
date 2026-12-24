#ifndef GAME_LAYOUT_FUNCS_H
#define GAME_LAYOUT_FUNCS_H

#include "game/layout.h"
#include "game/script_state.h"
#include "game/mob_part.h"

typedef struct MobLayout MobLayout;
typedef struct RenderTask RenderTask;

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
bool Layout_ShowPartImage(Layout *l, int part, unsigned char show);
bool Layout_CreateMob(Layout *l, int id, int packId);
bool Layout_CreateMobFromScript(Layout *l, Script *script, int packId);
#else
unsigned char Layout_ShowPart(Layout *l, int part, unsigned char show);
unsigned char Layout_ShowPartImage(Layout *l, int part, unsigned char show);
unsigned char Layout_CreateMob(Layout *l, int id, int packId);
unsigned char Layout_CreateMobFromScript(Layout *l, Script *script, int packId);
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
int LayoutRes_CreateVars(LayoutRes *res);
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

int Layout_SetImageBank(Layout *l, int bank);
int Layout_IsPlaying(Layout *l);
int Layout_IsPlayingMotion(Layout *l, int motion);
int Layout_GetFrame(Layout *l);
int Layout_GetMobFlags(Layout *l);
void Layout_SkipToEnd(Layout *l);
void Layout_ReverseMotion(Layout *l);
void Layout_SetStep(Layout *l, int step);
void Layout_ResetStep(Layout *l);
void Layout_ShowPartImageNamed(Layout *l, const char *name, unsigned char show);
int Layout_SetPartSlot(Layout *l, int part, int image, int index);
int Layout_SetPartSlotNamed(Layout *l, const char *name, int image, int index);
int Layout_ClearPartImage(Layout *l, int part);
int Layout_ClearPartImageNamed(Layout *l, const char *name);
int Layout_SetPartImage(Layout *l, int part, int image);
int Layout_SetPartImageNamed(Layout *l, const char *name, int image);
int Layout_GetPartImage(Layout *l, int part, int *image);
int Layout_GetPartImageNamed(Layout *l, const char *name, int *image);
int Layout_SetPartOffset(Layout *l, int part, const Vec2 *offset);
int Layout_SetPartOffsetNamed(Layout *l, const char *name, const Vec2 *offset);
int Layout_SetPartOffset3(Layout *l, int part, const Vec3W *offset);
int Layout_GetPartOffset3Named(Layout *l, const char *name, Vec3W *offset);
int Layout_GetPartOffset3(Layout *l, int part, Vec3W *offset);
void Layout_ResetPartOffsetNamed(Layout *l, const char *name);
void Layout_ResetPartOffset(Layout *l, int part);
void Layout_SetAllPartOffsets(Layout *l, const Vec2 *offset);
void Layout_SetPartFlags(Layout *l, int part, unsigned int flags);
void Layout_SetPartFlagsNamed(Layout *l, const char *name, unsigned int flags);
void Layout_ClearPartFlags(Layout *l, int part, unsigned int flags);
int Layout_HasPartFlags(Layout *l, int part, unsigned int flags);
void Layout_ReadPartPos3(Layout *l, int part, Vec4 *pos);
void Layout_GetPartPos3(Layout *l, int part, Vec4 *pos);
void Layout_SetPartPos(Layout *l, int part, const Vec2 *pos);
void Layout_SetPartPos3(Layout *l, int part, const Vec4 *pos);
void Layout_BindSwapX(Layout *l, int first, int second);
void Layout_BindSwapMatrix(Layout *l, int first, int second);
void Layout_BindSwapAlpha(Layout *l, int first, int second);
void Layout_SetPartColorNamed(Layout *l, const char *name, LayoutColor color);
void Layout_SetPartRgb(Layout *l, int part, LayoutColor rgb);
void Layout_SetPartRgbNamed(Layout *l, const char *name, LayoutColor rgb);
void Layout_SetPartAlphaNamed(Layout *l, const char *name, LayoutColor alpha);
void Layout_MulPartAlpha(Layout *l, int part, LayoutColor alpha);
void Layout_OverridePartRgb(Layout *l, int part, LayoutColor target);
LayoutColor Layout_GetPartRgbOverride(Layout *l, int part);
void Layout_OverridePartColor(Layout *l, int part, LayoutColor target);
void Layout_OverridePartColorNamed(Layout *l, const char *name, LayoutColor target);
void Layout_ClearPartColorOverride(Layout *l, int part);
void Layout_ClearPartColorOverrideNamed(Layout *l, const char *name);
void Layout_SetPartPulseStep(Layout *l, int part, int step);
void Layout_SetPartPulseStepNamed(Layout *l, const char *name, int step);
void Layout_StartFadeOut(Layout *l, float fade, float step);
void Layout_ClearFade(Layout *l);
int Layout_IsFadedOut(Layout *l);
void Layout_SetPartScale(Layout *l, int part, const Vec2A *scale);
void Layout_SetPartPriority(Layout *l, int part, int priority);
void Layout_SetPartPriorityNamed(Layout *l, const char *name, int priority);
int Layout_GetPartPriority(Layout *l, int part);
int Layout_GetPartPriorityNamed(Layout *l, const char *name);
void Layout_SetLayer(Layout *l, int layer);
int Layout_GetLayer(Layout *l);
void Layout_DrawFormattedText(Layout *l, const Vec2 *pos, const Vec2 *size, const char *text, int fontSize, unsigned int color, int limit, unsigned int priority);
void Layout_DrawWrappedText(Layout *l, const Vec2 *pos, const Vec2 *size, const char *text, int wrapWidth, int lineHeight, int lineCount, int fontSize, unsigned int color, int limit, unsigned int priority);
int Layout_HasFlags(Layout *l, unsigned int flags);
void Layout_SetPriority(Layout *l, int priority);
void Layout_NegatePriorities(Layout *l);
void Layout_RestorePriorities(Layout *l);
LayoutPart *Layout_GetPartInfoConst(Layout *l, int part);
int Layout_FindPartIndex(Layout *l, const char *name);
Script *Layout_GetScript(Layout *l);
Script *Layout_GetScriptConst(Layout *l);
Mob *Layout_GetMob(Layout *l);
LayoutPart *Layout_GetPartInfo(Layout *l, int part);
LayoutBind *Layout_FindFreeBind(Layout *l);
void Layout_ApplySwapX(Layout *l, LayoutBind *bind);
void Layout_ApplySwapY(Layout *l, LayoutBind *bind);
void Layout_ApplySwapMatrix(Layout *l, LayoutBind *bind);
void Layout_ApplySwapAlpha(Layout *l, LayoutBind *bind);
void Layout_SetVar(Layout *l, int var, int value);
int LayoutRes_CenterScripts(int id);
Script *LayoutRes_GetScript(int id, int bank, unsigned char reset, unsigned char copy);
int Layout_DeleteMob(Layout *l);
void Layout_ReturnScript(Layout *l, int id);
int Layout_SetScriptFrame(Layout *l, int bank);
int Layout_SetMobPart(Layout *l, int part, int image);
int Layout_SetMobPartSlot(Layout *l, int part, int image, int index);
void Layout_SetMobPartImage(Layout *l, int part, int image);
int LayoutMob_GetPartImage(Mob *mob, int part, int *image);
void LayoutMob_Draw(Mob *mob, float x, float y);
int LayoutMob_GetPartCount(Mob *mob);
int LayoutScript_GetPartCount(Script *script);
int LayoutMob_FindPart(Mob *mob, const char *name);
int LayoutScript_FindPart(Script *script, const char *name);
MobPart *LayoutMob_GetPart(Mob *mob, int part);
MobPart *LayoutScript_GetPart(Script *script, int part);
MobPart *LayoutMob_GetPartNamed(Mob *mob, const char *name);
void LayoutMob_SetPartNamed(Mob *mob, const char *name, const MobPart *task);
LayoutColor LayoutMob_GetPartColorNamed(Mob *mob, const char *name);
void LayoutMob_SetPartColorNamed(Mob *mob, const char *name, LayoutColor color);

Layout *Layout_Ctor(Layout *layout);
void Layout_Dtor(Layout *layout, int flags);
void Layout_InitGlobals(void);
void Layout_ReadPartPosColor(Layout *layout, int part, void *pos, Color *color);
int Layout_DrawFrame(MobLayout *layout, MobPart *part, int a2, int a3, float f0, float f1);
int Layout_DrawPart(MobLayout *layout, MobPart *part, int color, int no, float x, float y);
int Layout_DrawPartA(MobLayout *layout, MobPart *part, int color, int no, float x, float y);
int Layout_DrawPartB(MobLayout *layout, MobPart *part, int color, int no, float x, float y);
int Layout_GetPartOffset(MobLayout *layout, int a1, RenderTask *task, float *a3, float *t0, float *t1);

#ifdef __cplusplus
}
#endif

#endif
