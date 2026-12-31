#ifndef GAME_BATTLE_HUD_FUNCS_H
#define GAME_BATTLE_HUD_FUNCS_H

#include "game/ref.h"
#include "game/addr.h"
#include "game/bool.h"

typedef struct Actor Actor;
typedef struct BattleHud BattleHud;
typedef struct HudMarker HudMarker;
typedef struct BattleUnit BattleUnit;
typedef struct BattleResultInfo BattleResultInfo;
typedef struct Item Item;
typedef struct Layout Layout;
typedef union LayoutColor LayoutColor;
typedef struct Vec3W Vec3W;

#ifdef __cplusplus
struct Pos2W;

extern "C" {
#endif
void BattleHud_CheckNewSkill(BattleHud *hud);
void BattleHud_ClampPos(int *x, int *y);
int BattleHud_CountSupport(Addr k);
void BattleHud_Draw(BattleHud *hud);
void BattleHud_DrawCmdPanel(BattleHud *hud);
void BattleHud_DrawDamage(BattleHud *hud);
void BattleHud_DrawEven(BattleHud *hud);
void BattleHud_DrawFourDigits(int value, int origin, int y, unsigned int color, int priority);
void BattleHud_DrawHelp(void);
void BattleHud_DrawImageRect(unsigned int color, int texture, int, int mode, int priority, float x, float y, float width, float height, float u, float v);
void BattleHud_DrawItemList(BattleHud *hud);
void BattleHud_DrawLog(BattleHud *hud);
void BattleHud_DrawNumber4(int value, int origin, int y, LayoutColor input, int priority, int base, int spacing);
void BattleHud_DrawPercentBar(int origin, int y, unsigned int color, int texture, int right, int mode, int priority, unsigned int overlay, float percent, float change);
void BattleHud_DrawRecovery(BattleHud *hud);
void BattleHud_DrawResult(BattleHud *hud);
void BattleHud_DrawResultRow(BattleHud *hud, int *values, int kind);
void BattleHud_DrawSkillList(BattleHud *hud);
void BattleHud_DrawSkillRow(int iconX, int iconY, int nameX, int nameY, int costX, int costY, Addr skill, unsigned int color, int row, Actor *actor, unsigned char selected, unsigned int iconColor);
int BattleHud_DrawSprite(float x, float y, float scaleX, float scaleY, float angle, unsigned int color, int srcX, int srcY, int id, int layer, int priority, unsigned char right, unsigned char down);
void BattleHud_DrawStatusIcons(BattleHud *hud, int who);
void BattleHud_DrawSupport(BattleHud *battleHud);
void BattleHud_DrawUnitName(BattleUnit *view, int which, int pri);
void BattleHud_DrawUnitPanel(void *sArg, int side);
void BattleHud_DrawUnitPanels(BattleHud *hud);
void BattleHud_DrawVs(BattleHud *hud);
void BattleHud_EndLevelUp(BattleHud *hud);
void BattleHud_FillRect(unsigned int color, int texture, int mode, int priority, float x, float y, float width, float height);
#ifdef __cplusplus
void BattleHud_StartResult(BattleHud *hud, BattleResultInfo result);
Pos2W BattleHud_GetMarkerPos(BattleHud *hud, HudMarker marker);
#endif
LayoutColor BattleHud_GetCmdColor(BattleHud *hud, int index, int alpha);
int BattleHud_GetDialogResult(BattleHud *hud);
int BattleHud_GetHelpKind(void);
void BattleHud_GetHouguImages(int index, int unused, int kind, int action, int *first, int *second, int *third, const char **label);
void BattleHud_HideLog(BattleHud *hud);
void BattleHud_HideLogParts(BattleHud *hud);
void BattleHud_HideTurnCount(BattleHud *hud);
BattleHud *BattleHud_Init(BattleHud *hud);
int BattleHud_IsCmdPanelDone(BattleHud *p0);
unsigned char BattleHud_IsCmdPanelReady(BattleHud *hud);
int BattleHud_IsVsDone(BattleHud *hud);
void BattleHud_LoadFiles(BattleHud *hud);
void BattleHud_LoadResult(BattleHud *hud);
void BattleHud_OpenCmdPanel(BattleHud *hud, int kind, bool restart, bool skip, bool on);
void BattleHud_OpenDialog(BattleHud *hud);
void BattleHud_PlayVs(BattleHud *hud, int vsStep);
void BattleHud_ProjectBone(Addr unused, BattleUnit *battleUnit, int kind, int x, int y, Vec3W *out);
void BattleHud_ReleaseVs(BattleHud *hud);
void BattleHud_RequestVs(BattleHud *hud);
void BattleHud_SetHelpText(BattleHud *hud, const char *text, void *unused);
void BattleHud_SetHitIcons(Layout *layout, unsigned int mask);
void BattleHud_SetNumber(Layout *display, int value, int base);
void BattleHud_SetResultLevels(BattleHud *counter, int first, int second);
void BattleHud_SetTwoDigits(BattleHud *counter, int value, const char *tens, const char *ones);
void BattleHud_ShowActionHelp(BattleHud *self, BattleUnit *unit);
void BattleHud_ShowDamage(BattleHud *hud, int idx, int value, int x, int y, int z, unsigned int flags);
void BattleHud_ShowEven(BattleHud *hud);
void BattleHud_ShowExtraAttack(BattleHud *hud);
void BattleHud_ShowRecovery(BattleHud *hud, int idx, int cur, int max, int x, int y, int z, int show);
void BattleHud_ShowText(BattleHud *hud, Addr p1, int frames);
void BattleHud_ShowTurnCount(BattleHud *hud);
void BattleHud_Update(BattleHud *hud);
void BattleHud_UpdateCmdPanel(BattleHud *hud);
void BattleHud_UpdateDamage(BattleHud *hud);
void BattleHud_UpdateEven(BattleHud *hud);
void BattleHud_UpdateListCursor(void *s, int *cur, int *top);
void BattleHud_UpdateLog(BattleHud *hud);
void BattleHud_UpdateRecovery(BattleHud *hud);
void BattleHud_UpdateResult(BattleHud *hud);
int BattleHud_UpdateResultEnd(BattleHud *hud);
void BattleHud_UpdateSupport(BattleHud *battleHud);
void BattleHud_UpdateVs(BattleHud *hud);
#ifdef __cplusplus
void BattleHud_DrawFiveDigits(int value, int origin, int y, unsigned int color, bool prefix);
void BattleHud_DrawItemRow(int iconX, int iconY, int nameX, int nameY, int numX, int numY, int markX, int markY, Item *item, int row, bool selected, int number, int color, int iconColor);
void BattleHud_DrawSevenDigits(int value, int origin, int y, unsigned int color, bool prefix);
bool BattleHud_LoadVs(BattleHud *hud);
void BattleHud_OpenSupport(BattleHud *hud, bool on);
void BattleHud_SetLog(BattleHud *hud, int who, bool hide);
}
#endif

#endif
