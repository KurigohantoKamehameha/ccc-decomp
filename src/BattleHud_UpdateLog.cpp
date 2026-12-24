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
    if (s->f894 != -1) {
        s->f890++;
        s->f890 = Clamp(s->f890, 0, 4);
    }
    BattleHud_HideLogParts(s);
    Layout_ShowPartNamed(&s->l480, s_log_pc_bg, true);
    Layout_ShowPartNamed(&s->l480, s_log_enm_bg, true);
    Layout_ShowPartNamed(&s->l480, s_cmd_pc_00, true);
    Layout_ShowPartNamed(&s->l480, s_cmd_pc_01, true);
    Layout_ShowPartNamed(&s->l480, s_cmd_enm_00, true);
    Layout_ShowPartNamed(&s->l480, s_cmd_enm_01, true);
    for (int i = 0; i < 2; i++) {
        if (s->f898[i].d != -1) {
            Layout_ClearFlags(&s->l480, g_LayoutHidden);
            int id = s->f898[i].a + 0x1F4005C;
            if (i == 0)
                Layout_SetPartNamed(&s->l480, s_chain_no_pc, id);
            else if (i == 1)
                Layout_SetPartNamed(&s->l480, s_chain_no_enm, id);
            Battle_GetActionIdx();
            Side a = Battle_GetSide(0);
            Side b = Battle_GetSide(1);
            if (s->f898[i].d == 0) {
                Layout_PlayMotion(&s->l480, 0x10, 1, 0);
                s->f898[i].d = 4;
            } else if (s->f898[i].d == 1) {
                if (!Layout_IsPlayingMotion(&s->l480, 0x11))
                    Layout_PlayMotion(&s->l480, 0x10, 1, 0);
                s->f898[i].d = 4;
            } else if (s->f898[i].d == 2) {
                if (!Layout_IsPlayingMotion(&s->l480, 0x11))
                    Layout_PlayMotion(&s->l480, 0x10, 1, 1);
                s->f898[i].d = 5;
            } else if (s->f898[i].d == 3) {
            } else if (s->f898[i].d == 4) {
                if (Layout_IsMotionStop(&s->l480))
                    s->f898[i].d = 3;
            } else if (s->f898[i].d == 5) {
                if (Layout_IsMotionStop(&s->l480))
                    s->f898[i].d = -1;
            }
        }
        if (s->f8F0[i].id != -1) {
            if (s->f8F0[i].state == 0) {
                if (++s->f8F0[i].time > 5) {
                    s->f8F0[i].state = 1;
                    s->f8F0[i].time = 0;
                }
            } else if (s->f8F0[i].state == 1) {
                if (++s->f8F0[i].time > 19) {
                    s->f8F0[i].state = 2;
                    s->f8F0[i].time = 0;
                }
            } else if (s->f8F0[i].state == 2) {
                if (++s->f8F0[i].time > 3)
                    s->f8F0[i].id = -1;
            }
        }
    }
}
