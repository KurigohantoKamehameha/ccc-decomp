#include "game/layout.h"
#include "game/battle_hud.h"

struct Side;
extern "C" void BattleSide_Ctor(Side *);
extern "C" void func_0884E748(Side *, int);
struct Side { int w[67]; Side() { BattleSide_Ctor(this); } ~Side() { func_0884E748(this, 2); } };
extern "C" {
extern const char s_log_pc_bg[1], s_log_enm_bg[1], s_cmd_pc_00[1], s_cmd_pc_01[1], s_cmd_enm_00[1], s_cmd_enm_01[1], s_chain_no_pc[1], s_chain_no_enm[1];
extern int g_LayoutHidden;
void BattleHud_HideLogParts(BattleHud *);
void Layout_ShowPartNamed(Layout *, const char *, bool);
void Layout_SetPartNamed(Layout *, const char *, int);
void Layout_ClearFlags(Layout *, int);
void Layout_PlayMotion(Layout *, int, int, int);
bool Layout_IsMotionStop(Layout *);
bool Layout_IsPlayingMotion(Layout *, int);
int Battle_GetActionIdx(void);
Side Battle_GetSide(int);
}
inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }
extern "C" void BattleHud_UpdateLog(BattleHud *s)
{
    if (s->logId != -1) {
        s->logFrame++;
        s->logFrame = Clamp(s->logFrame, 0, 4);
    }
    BattleHud_HideLogParts(s);
    Layout_ShowPartNamed(&s->helpLayout, s_log_pc_bg, true);
    Layout_ShowPartNamed(&s->helpLayout, s_log_enm_bg, true);
    Layout_ShowPartNamed(&s->helpLayout, s_cmd_pc_00, true);
    Layout_ShowPartNamed(&s->helpLayout, s_cmd_pc_01, true);
    Layout_ShowPartNamed(&s->helpLayout, s_cmd_enm_00, true);
    Layout_ShowPartNamed(&s->helpLayout, s_cmd_enm_01, true);
    for (int i = 0; i < 2; i++) {
        if (s->logSlots[i].d != -1) {
            Layout_ClearFlags(&s->helpLayout, g_LayoutHidden);
            int id = s->logSlots[i].a + 0x1F4005C;
            if (i == 0)
                Layout_SetPartNamed(&s->helpLayout, s_chain_no_pc, id);
            else if (i == 1)
                Layout_SetPartNamed(&s->helpLayout, s_chain_no_enm, id);
            Battle_GetActionIdx();
            Side a = Battle_GetSide(0);
            Side b = Battle_GetSide(1);
            if (s->logSlots[i].d == 0) {
                Layout_PlayMotion(&s->helpLayout, 0x10, 1, 0);
                s->logSlots[i].d = 4;
            } else if (s->logSlots[i].d == 1) {
                if (!Layout_IsPlayingMotion(&s->helpLayout, 0x11))
                    Layout_PlayMotion(&s->helpLayout, 0x10, 1, 0);
                s->logSlots[i].d = 4;
            } else if (s->logSlots[i].d == 2) {
                if (!Layout_IsPlayingMotion(&s->helpLayout, 0x11))
                    Layout_PlayMotion(&s->helpLayout, 0x10, 1, 1);
                s->logSlots[i].d = 5;
            } else if (s->logSlots[i].d == 3) {
            } else if (s->logSlots[i].d == 4) {
                if (Layout_IsMotionStop(&s->helpLayout))
                    s->logSlots[i].d = 3;
            } else if (s->logSlots[i].d == 5) {
                if (Layout_IsMotionStop(&s->helpLayout))
                    s->logSlots[i].d = -1;
            }
        }
        if (s->logTurns[i].id != -1) {
            if (s->logTurns[i].state == 0) {
                if (++s->logTurns[i].time > 5) {
                    s->logTurns[i].state = 1;
                    s->logTurns[i].time = 0;
                }
            } else if (s->logTurns[i].state == 1) {
                if (++s->logTurns[i].time > 19) {
                    s->logTurns[i].state = 2;
                    s->logTurns[i].time = 0;
                }
            } else if (s->logTurns[i].state == 2) {
                if (++s->logTurns[i].time > 3)
                    s->logTurns[i].id = -1;
            }
        }
    }
}
