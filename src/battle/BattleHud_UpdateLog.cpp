#include "game/layout.h"
#include "game/battle_hud.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/battle_side_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"

struct Side {
    int w[67];

    Side() { BattleSide_Ctor((BattleSide *)this); }

    ~Side() { BattleSide_Dtor((BattleSide *)this, 2); }
};

extern "C" {
extern const char s_log_pc_bg[1], s_log_enm_bg[1], s_cmd_pc_00[1], s_cmd_pc_01[1], s_cmd_enm_00[1], s_cmd_enm_01[1],
    s_chain_no_pc[1], s_chain_no_enm[1];
}

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

void BattleHud_UpdateLog(BattleHud *hud)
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
        if (hud->logSlots[i].state != -1) {
            Layout_ClearFlags(&hud->helpLayout, g_LayoutHidden);
            int id = hud->logSlots[i].chain + 0x1F4005C;
            if (i == 0)
                Layout_SetPartNamed(&hud->helpLayout, s_chain_no_pc, id);
            else if (i == 1)
                Layout_SetPartNamed(&hud->helpLayout, s_chain_no_enm, id);
            Battle_GetActionIdx();
            Side a = Battle_GetSide(0);
            Side b = Battle_GetSide(1);
            if (hud->logSlots[i].state == 0) {
                Layout_PlayMotion(&hud->helpLayout, 0x10, 1, 0);
                hud->logSlots[i].state = 4;
            } else if (hud->logSlots[i].state == 1) {
                if (!Layout_IsPlayingMotion(&hud->helpLayout, 0x11))
                    Layout_PlayMotion(&hud->helpLayout, 0x10, 1, 0);
                hud->logSlots[i].state = 4;
            } else if (hud->logSlots[i].state == 2) {
                if (!Layout_IsPlayingMotion(&hud->helpLayout, 0x11))
                    Layout_PlayMotion(&hud->helpLayout, 0x10, 1, 1);
                hud->logSlots[i].state = 5;
            } else if (hud->logSlots[i].state == 3) {
            } else if (hud->logSlots[i].state == 4) {
                if (Layout_IsMotionStop(&hud->helpLayout))
                    hud->logSlots[i].state = 3;
            } else if (hud->logSlots[i].state == 5) {
                if (Layout_IsMotionStop(&hud->helpLayout))
                    hud->logSlots[i].state = -1;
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
