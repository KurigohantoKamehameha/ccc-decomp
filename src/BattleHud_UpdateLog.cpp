#include "game/layout.h"
#include "game/battle_hud.h"

struct Side;
extern "C" void BattleSide_Ctor(Side *);
extern "C" void BattleSide_Dtor(Side *, int);

struct Side {
    int w[67];

    Side() { BattleSide_Ctor(this); }

    ~Side() { BattleSide_Dtor(this, 2); }
};

extern "C" {
extern const char s_log_pc_bg[1], s_log_enm_bg[1], s_cmd_pc_00[1], s_cmd_pc_01[1], s_cmd_enm_00[1], s_cmd_enm_01[1],
    s_chain_no_pc[1], s_chain_no_enm[1];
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

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

extern "C" void BattleHud_UpdateLog(BattleHud *hud)
{
    if (hud->logId != -1) {
        hud->logFrame++;
        hud->logFrame = Clamp(hud->logFrame, 0, 4);
    }
    BattleHud_HideLogParts(hud);
    Layout_ShowPartNamed(&hud->helpLayout, s_log_pc_bg, true);
    Layout_ShowPartNamed(&hud->helpLayout, s_log_enm_bg, true);
    Layout_ShowPartNamed(&hud->helpLayout, s_cmd_pc_00, true);
    Layout_ShowPartNamed(&hud->helpLayout, s_cmd_pc_01, true);
    Layout_ShowPartNamed(&hud->helpLayout, s_cmd_enm_00, true);
    Layout_ShowPartNamed(&hud->helpLayout, s_cmd_enm_01, true);
    for (int i = 0; i < 2; i++) {
        if (hud->logSlots[i].d != -1) {
            Layout_ClearFlags(&hud->helpLayout, g_LayoutHidden);
            int id = hud->logSlots[i].a + 0x1F4005C;
            if (i == 0)
                Layout_SetPartNamed(&hud->helpLayout, s_chain_no_pc, id);
            else if (i == 1)
                Layout_SetPartNamed(&hud->helpLayout, s_chain_no_enm, id);
            Battle_GetActionIdx();
            Side a = Battle_GetSide(0);
            Side b = Battle_GetSide(1);
            if (hud->logSlots[i].d == 0) {
                Layout_PlayMotion(&hud->helpLayout, 0x10, 1, 0);
                hud->logSlots[i].d = 4;
            } else if (hud->logSlots[i].d == 1) {
                if (!Layout_IsPlayingMotion(&hud->helpLayout, 0x11))
                    Layout_PlayMotion(&hud->helpLayout, 0x10, 1, 0);
                hud->logSlots[i].d = 4;
            } else if (hud->logSlots[i].d == 2) {
                if (!Layout_IsPlayingMotion(&hud->helpLayout, 0x11))
                    Layout_PlayMotion(&hud->helpLayout, 0x10, 1, 1);
                hud->logSlots[i].d = 5;
            } else if (hud->logSlots[i].d == 3) {
            } else if (hud->logSlots[i].d == 4) {
                if (Layout_IsMotionStop(&hud->helpLayout))
                    hud->logSlots[i].d = 3;
            } else if (hud->logSlots[i].d == 5) {
                if (Layout_IsMotionStop(&hud->helpLayout))
                    hud->logSlots[i].d = -1;
            }
        }
        if (hud->logTurns[i].id != -1) {
            if (hud->logTurns[i].state == 0) {
                if (++hud->logTurns[i].time > 5) {
                    hud->logTurns[i].state = 1;
                    hud->logTurns[i].time = 0;
                }
            } else if (hud->logTurns[i].state == 1) {
                if (++hud->logTurns[i].time > 19) {
                    hud->logTurns[i].state = 2;
                    hud->logTurns[i].time = 0;
                }
            } else if (hud->logTurns[i].state == 2) {
                if (++hud->logTurns[i].time > 3)
                    hud->logTurns[i].id = -1;
            }
        }
    }
}
