#ifndef GAME_LAYOUT_FUNCS_H
#define GAME_LAYOUT_FUNCS_H

#include "game/ref.h"
#include "game/addr.h"
#include "game/bool.h"
#include "game/layout.h"
#include "game/script_state.h"
#include "game/mob_part.h"

typedef struct MobLayout MobLayout;
typedef struct RenderTask RenderTask;

typedef struct LayoutRes {
    int id;
    int count;
    REF(int) used;
    REF(Script) scripts;
    REF(void) f10;
    REF(int) vars;
} LayoutRes;

#ifdef __cplusplus
extern "C" {
#endif

bool Layout_ShowPart(Layout *l, Addr part, bool show);
bool Layout_ShowPartImage(Layout *l, Addr part, bool show);
bool Layout_CreateMob(Layout *l, int id, int packId);
bool Layout_CreateMobFromScript(Layout *l, Script *script, int packId);
int Mob_GetFlags(Mob *mob);
void Mob_Delete(Mob *mob);
void Mob_SetTime(Mob *mob, int time);
void Mob_Draw(Script *script, float x, float y, int a);
void Mob_SetFrame(Script *script, int frame);
void Mob_SetPartFrame(Script *script, Addr part, Addr frame);
void Mob_SetPartFlags(Script *script, int flags);
void Mob_ClearPartFlags(Script *script, int flags);
void Mob_SetPriority(Script *script, int priority);
void Mob_NegatePriorities(Script *script);
void Mob_RestorePriorities(Script *script);
void Mob_SetPartPriority(Script *script, Addr part, int priority);
int Mob_GetPartPriority(Script *script, Addr part);
int Mob_GetPartCount(Script *script);
void Mob_GetPartPos(Script *script, Addr part, void *pos);
void Mob_SetPartPos(Script *script, Addr part, const void *pos);
void Mob_SetPartOffset(Script *script, Addr part, const void *offset);
void Mob_SetPartImage(Script *script, Addr part, int index, Addr image);
int Mob_GetPartImage(Script *script, Addr part, int index);
int Mob_FindPart(Script *script, const char *name);
LayoutColor Mob_GetPartColor(Script *script, Addr part);
void Mob_SetPartColor(Script *script, Addr part, LayoutColor color);
void LayoutRes_ReturnCopy(int id, Script *copy);
Script *LayoutRes_Get(int id, int shared);
LayoutRes *LayoutRes_Find(int id);
int LayoutRes_CreateVars(LayoutRes *res);
void Mob_SetVar(LayoutRes *res, int var, Addr value);
Mob *Mob_CreateOrFail(int slots, Script *script, int cap, unsigned int flags, void *source);
Addr Mob_Play(Mob *mob, int pack, int id, int backwards);
void Mob_Update(Mob *mob);
void Mob_UpdateOwnerParts(Mob *mob);
int Mob_ResetPartMatrix(Script *script, int part);
int Mob_GetPartMatrix(Script *script, int part, float **mtx);
int Mob_SetPartMatrix(Script *script, int part, const float *mtx);
void Mob_SetPartScale(Script *script, Addr part, const Vec2A *scale);
void Mob_MoveRootParts(Script *script, const Vec3A *offset);

Layout *Layout_Init(Layout *l);
void Layout_Delete(Layout *l, int flags);
int Layout_Release(Layout *l);
void Layout_Draw(Layout *l);
void Layout_Update(Layout *l);
void Layout_Setup(Layout *l, int id, int packId, int bank, unsigned char reset, unsigned char shared);
void Layout_DrawTextNamed(Layout *l, const char *part, const Vec2 *size, const char *text, const Vec2 *offset, int limit, unsigned int priority, unsigned int color, bool tint);
void Layout_DrawText(Layout *l, const Vec2 *pos, const Vec2 *size, const char *text, unsigned int color, int limit, unsigned int priority);
void Layout_PlayMotion(Layout *l, int motion, bool restart, bool loop);
void Layout_TryPlayMotion(Layout *l, int motion, bool restart, bool loop);
bool Layout_IsMotionStop(Layout *l);
bool Layout_IsMotionStopAt(Layout *l, int motion);
void Layout_ShowPartNamed(Layout *l, const char *name, bool show);
int Layout_SetPart(Layout *l, Addr part, Addr image);
int Layout_SetPartNamed(Layout *l, const char *name, Addr image);
void Layout_GetPartPos(Layout *l, Addr part, Vec2 *pos);
void Layout_ResetParts(Layout *l);
LayoutColor Layout_GetPartColor(Layout *l, Addr part);
LayoutColor Layout_GetPartColorNamed(Layout *l, const char *name);
void Layout_SetPartColor(Layout *l, Addr part, LayoutColor color);
void Layout_SetPartAlpha(Layout *l, Addr part, LayoutColor alpha);
void Layout_SetFlags(Layout *l, unsigned int flags);
void Layout_ClearFlags(Layout *l, unsigned int flags);
Addr Layout_FindPart(Layout *l, const char *name);
MobPart *Layout_GetPart(Layout *l, Addr part);

int Layout_SetImageBank(Layout *l, int bank);
int Layout_IsPlaying(Layout *l);
int Layout_IsPlayingMotion(Layout *l, int motion);
int Layout_GetFrame(Layout *l);
int Layout_GetMobFlags(Layout *l);
void Layout_SkipToEnd(Layout *l);
void Layout_ReverseMotion(Layout *l);
void Layout_SetStep(Layout *l, int step);
void Layout_ResetStep(Layout *l);
void Layout_ShowPartImageNamed(Layout *l, const char *name, bool show);
int Layout_SetPartSlot(Layout *l, Addr part, int image, int index);
int Layout_SetPartSlotNamed(Layout *l, const char *name, int image, int index);
int Layout_ClearPartImage(Layout *l, Addr part);
int Layout_ClearPartImageNamed(Layout *l, const char *name);
int Layout_SetPartImage(Layout *l, Addr part, int image);
int Layout_SetPartImageNamed(Layout *l, const char *name, int image);
int Layout_GetPartImage(Layout *l, Addr part, int *image);
int Layout_GetPartImageNamed(Layout *l, const char *name, int *image);
int Layout_SetPartOffset(Layout *l, Addr part, const Vec2 *offset);
int Layout_SetPartOffsetNamed(Layout *l, const char *name, const Vec2 *offset);
int Layout_SetPartOffset3(Layout *l, Addr part, const Vec3W *offset);
int Layout_GetPartOffset3Named(Layout *l, const char *name, Vec3W *offset);
int Layout_GetPartOffset3(Layout *l, Addr part, Vec3W *offset);
void Layout_ResetPartOffsetNamed(Layout *l, const char *name);
void Layout_ResetPartOffset(Layout *l, Addr part);
void Layout_SetAllPartOffsets(Layout *l, const Vec2 *offset);
void Layout_SetPartFlags(Layout *l, Addr part, unsigned int flags);
void Layout_SetPartFlagsNamed(Layout *l, const char *name, unsigned int flags);
void Layout_ClearPartFlags(Layout *l, Addr part, unsigned int flags);
int Layout_HasPartFlags(Layout *l, Addr part, unsigned int flags);
void Layout_ReadPartPosColor(Layout *l, int part, Vec4 *pos, LayoutColor *color);
void Layout_ReadPartPos3(Layout *l, Addr part, Vec4 *pos);
void Layout_GetPartPos3(Layout *l, Addr part, Vec4 *pos);
void Layout_SetPartPos(Layout *l, Addr part, const Vec2 *pos);
void Layout_SetPartPos3(Layout *l, Addr part, const Vec4 *pos);
void Layout_BindSwapX(Layout *l, Addr first, Addr second);
void Layout_BindSwapMatrix(Layout *l, Addr first, Addr second);
void Layout_BindSwapAlpha(Layout *l, Addr first, Addr second);
void Layout_SetPartColorNamed(Layout *l, const char *name, LayoutColor color);
void Layout_SetPartRgb(Layout *l, Addr part, LayoutColor rgb);
void Layout_SetPartRgbNamed(Layout *l, const char *name, LayoutColor rgb);
void Layout_SetPartAlphaNamed(Layout *l, const char *name, LayoutColor alpha);
void Layout_MulPartAlpha(Layout *l, Addr part, LayoutColor alpha);
void Layout_OverridePartRgb(Layout *l, Addr part, LayoutColor target);
LayoutColor Layout_GetPartRgbOverride(Layout *l, Addr part);
void Layout_OverridePartColor(Layout *l, Addr part, LayoutColor target);
void Layout_OverridePartColorNamed(Layout *l, const char *name, LayoutColor target);
void Layout_ClearPartColorOverride(Layout *l, Addr part);
void Layout_ClearPartColorOverrideNamed(Layout *l, const char *name);
void Layout_SetPartPulseStep(Layout *l, Addr part, int step);
void Layout_SetPartPulseStepNamed(Layout *l, const char *name, int step);
void Layout_StartFadeOut(Layout *l, float fade, float step);
void Layout_ClearFade(Layout *l);
int Layout_IsFadedOut(Layout *l);
void Layout_SetPartScale(Layout *l, Addr part, const Vec2A *scale);
void Layout_SetPartPriority(Layout *l, Addr part, int priority);
void Layout_SetPartPriorityNamed(Layout *l, const char *name, int priority);
int Layout_GetPartPriority(Layout *l, Addr part);
int Layout_GetPartPriorityNamed(Layout *l, const char *name);
void Layout_SetLayer(Layout *l, int layer);
int Layout_GetLayer(Layout *l);
void Layout_DrawFormattedText(Layout *l, const Vec2 *pos, const Vec2 *size, const char *text, int fontSize, unsigned int color, int limit, unsigned int priority);
void Layout_DrawWrappedText(Layout *l, const Vec2 *pos, const Vec2 *size, const char *text, int wrapWidth, int lineHeight, int lineCount, int fontSize, unsigned int color, int limit, unsigned int priority);
int Layout_HasFlags(Layout *l, unsigned int flags);
void Layout_SetPriority(Layout *l, int priority);
void Layout_NegatePriorities(Layout *l);
void Layout_RestorePriorities(Layout *l);
LayoutPart *Layout_GetPartInfoConst(Layout *l, Addr part);
int Layout_FindPartIndex(Layout *l, const char *name);
Script *Layout_GetScript(Layout *l);
Script *Layout_GetScriptConst(Layout *l);
Mob *Layout_GetMob(Layout *l);
LayoutPart *Layout_GetPartInfo(Layout *l, Addr part);
LayoutBind *Layout_FindFreeBind(Layout *l);
void Layout_ApplySwapX(Layout *l, LayoutBind *bind);
void Layout_ApplySwapY(Layout *l, LayoutBind *bind);
void Layout_ApplySwapMatrix(Layout *l, LayoutBind *bind);
void Layout_ApplySwapAlpha(Layout *l, LayoutBind *bind);
void Layout_SetVar(Layout *l, int var, Addr value);
int LayoutRes_CenterScripts(int id);
Script *LayoutRes_GetScript(int id, int bank, unsigned char reset, unsigned char copy);
int Layout_DeleteMob(Layout *l);
void Layout_ReturnScript(Layout *l, int id);
int Layout_SetScriptFrame(Layout *l, int bank);
int Layout_SetMobPart(Layout *l, Addr part, Addr image);
int Layout_SetMobPartSlot(Layout *l, Addr part, int image, int index);
void Layout_SetMobPartImage(Layout *l, Addr part, int image);
int LayoutMob_GetPartImage(Mob *mob, Addr part, int *image);
void LayoutMob_Draw(Mob *mob, float x, float y);
int LayoutMob_GetPartCount(Mob *mob);
int LayoutScript_GetPartCount(Script *script);
Addr LayoutMob_FindPart(Mob *mob, const char *name);
Addr LayoutScript_FindPart(Script *script, const char *name);
MobPart *LayoutMob_GetPart(Mob *mob, Addr part);
MobPart *LayoutScript_GetPart(Script *script, Addr part);
MobPart *LayoutMob_GetPartNamed(Mob *mob, const char *name);
void LayoutMob_SetPartNamed(Mob *mob, const char *name, const MobPart *task);
LayoutColor LayoutMob_GetPartColorNamed(Mob *mob, const char *name);
void LayoutMob_SetPartColorNamed(Mob *mob, const char *name, LayoutColor color);

Layout *Layout_Ctor(Layout *layout);
void Layout_Dtor(Layout *layout, int flags);
void Layout_InitGlobals(void);
int Layout_DrawFrame(MobLayout *layout, MobPart *part, int color, int overridesColor, float x, float y);
int Layout_DrawPart(MobLayout *layout, MobPart *part, int color, int index, float x, float y);
int Layout_DrawPartA(MobLayout *layout, MobPart *part, int color, int no, float x, float y);
int Layout_DrawPartB(MobLayout *layout, MobPart *part, int color, int no, float x, float y);
int Layout_GetPartOffset(MobLayout *layout, int index, RenderTask *task, float *offset, float *scale, float *rotation);

#ifdef __cplusplus
}
#endif

#endif
