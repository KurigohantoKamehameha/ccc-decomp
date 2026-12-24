#include "game/layout.h"
#include "game/battle_hud.h"

struct Pad { int f[21]; int f54; bool Hit() const { return f54 == 0; } };
extern "C" {
extern Pad g_Pad;
extern void *g_Sound;
extern unsigned char g_ResultHasMoney;
void BattleHud_LoadResult(BattleHud *);
bool Layout_IsMotionStop(Layout *);
void Money_Add(int);
bool Save_StepLevelUp(int *, int *);
void BattleHud_CheckNewSkill(BattleHud *);
void BattleHud_EndLevelUp(BattleHud *);
void Sound_PlaySeIndex(void *, int, bool, int, int, int);
void FadeRect_Update(void *);
void Layout_Update(Layout *);
void CharaAssets_Update(void);
}
inline void Se(int id, bool ch, int vol) { Sound_PlaySeIndex(g_Sound, id, ch, 0, vol, 0x40); }
extern "C" void BattleHud_UpdateResult(BattleHud *s)
{
if (s->resultPage == 0) {
int ok = 0;
int snd = 0;
int st = s->resultState;
if (st == 0) { BattleHud_LoadResult(s); s->resultState = 1; }
else if (st == 1) {
if (!Layout_IsMotionStop(&s->resultLayout)) ok = 0;
else {
if (s->resultFrame >= 10) { s->resultState = 2; if (g_ResultHasMoney) { snd = g_ResultHasMoney; Money_Add(s->resultMoney); } }
else ok = 0;
s->resultFrame++;
}
} else if (st == 2) ok = 1;
else if (st == 3) { if (!Layout_IsMotionStop(&s->resultLayout)) ok = 0; else { st = 2; s->resultState = 2; } }
if (s->resultExp <= 0 || s->resultLevel >= 99) ok = 0;
if (s->resultState >= 2 && (s->resultExp <= 0 || s->resultLevel >= 99)) s->resultState = s->prevLevel == s->resultLevel ? 4 : 5;
if (s->resultState != 0 && s->resultState != 1 && s->resultState != 4 && g_Pad.Hit() && s->resultSkipped == 0 && s->resultPage != 1 && ok) {
s->resultSkipped = 1;
int moved = 0;
do {
if (Save_StepLevelUp(&s->resultExp, &s->resultLevel)) { moved = 1; BattleHud_CheckNewSkill(s); }
} while (s->resultLevel < 99 && s->resultExp > 0);
if (moved) BattleHud_EndLevelUp(s); else Se(8, true, 0x7F);
ok = 0;
}
int done = 0;
if (ok) {
if (Save_StepLevelUp(&s->resultExp, &s->resultLevel)) { BattleHud_CheckNewSkill(s); BattleHud_EndLevelUp(s); }
done = 1;
}
if (done && s->resultState >= 2) Se(9, true, 0x40);
if (snd) { g_ResultHasMoney = 0; Se(0xB, true, 0x40); }
} else if (s->resultPage == 1) {
if (Layout_IsMotionStop(&s->resultLayout)) s->resultState = 4;
}
FadeRect_Update(s->resultFade);
Layout_Update(&s->resultLayout);
s->blinkTimer[0] += 0.05f; if (s->blinkTimer[0] > 1.0f) { *(bool *)&s->blinkOn[0] ^= 1; s->blinkTimer[0] = 0.0f; }
CharaAssets_Update();
if (s->f7EC & 4) {
if (s->fAE0 >= 18) { Se(0x4C, false, 0x7F); s->f7EC &= ~4; s->fAE0 = 0; }
else s->fAE0++;
}
}
