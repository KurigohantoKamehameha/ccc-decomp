#include "game/battle.h"
#include "game/battle_hud.h"
#include "game/vec.h"
#include "game/layout.h"
#include "game/item_param.h"
#include "game/scroll_bar_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/sound_funcs.h"
#include "game/flag_funcs.h"
#include "game/scroll_bar_state_funcs.h"
#include "game/pad_funcs.h"
#include "game/skill_funcs.h"
#include "game/battle_funcs.h"
#include "game/item_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/battle_cmd_funcs.h"
#include "game/master_funcs.h"
#include "game/layout_funcs.h"
#include "game/hud_globals.h"
#include "game/sound_globals.h"
#include "game/battle_hud_globals.h"
#include "game/story_flags.h"
#include "game/chara_funcs.h"
#include "game/menu_indicator_funcs.h"

inline void UseSupport(Battle *battle, int kind, int category, int item, int skill)
{
    int action = battle->actionIdx;
    battle->side[0].support.kind = kind;
    battle->side[0].support.category = category;
    battle->side[0].support.item = item;
    battle->side[0].support.skill = skill;
    battle->side[0].supportAction = action;
}

inline void SpendMp(Battle *battle, int mp)
{
    battle->side[0].mpUsed += mp;
}

inline void PickCmd(Battle *battle, int cmd, bool free)
{
    int action = battle->actionIdx;
    *(action + battle->side[0].freeCmds) = free;
    battle->side[0].cmd[battle->actionIdx] = cmd;
    if (++battle->actionIdx >= 6) {
        battle->actionIdx = 6;
        battle->side[0].pickedCmd = 0;
        BattleHud_OpenCmdPanel(battle->hud, 2, 1, 0, 1);
    }
}

struct Btn {
    int state, pressed;
};

struct Pad {
    char p0[0x10];
    Btn btn[16];
};

extern "C" {
extern Pad g_Pad;

extern const char s_btl_spt_00[1], s_btl_spt_01[1];
}

inline bool Hit(int i)
{
    return g_Pad.btn[i].pressed == 0;
}

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, 0x7F, 0x40);
}

inline BattleUnit *At(BattleUnit **p, int i)
{
    return p[i];
}

inline int AtI(int *p, int i)
{
    return p[i];
}

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

void BattleHud_UpdateSupport(BattleHud *battleHud)
{
    g_HudMpDrain = 0.0f;
    int n = battleHud->supportKind;
    if (battleHud->supportLayout.motion == 6) {
        if (Layout_IsMotionStop(&battleHud->supportLayout)) {
            if (Hit(9)) {
                Layout_PlayMotion(&battleHud->supportLayout, 7, 1, 0);
                Pad_Clear((PadRepeat *)&g_Pad);
                Play(5, true);
            } else if (Hit(5) || Hit(6) || Hit(4) || Hit(2)) {
                ScrollBarState *old = &battleHud->scrollStates[n];
                if (Hit(5) || Hit(4)) {
                    if (--battleHud->supportKind < 0)
                        battleHud->supportKind = 2;
                } else if (Hit(6) || Hit(2)) {
                    if (++battleHud->supportKind >= 3)
                        battleHud->supportKind = 0;
                }
                g_BattleHelpVisible = 0;
                Play(15, false);
                Vec2A p;
                p.x = 0.0f;
                p.y = battleHud->supportRow[battleHud->supportKind] * 21;
                Layout_SetPartOffset(&battleHud->supportLayout, 2, (const Vec2 *)&p);
                if (!battleHud->scrollStates[battleHud->supportKind].enabled) {
                    ScrollBarState t, r;
                    ScrollBarState_Assign(&r, &battleHud->scrollBar.current);
                    t = r;
                    *old = t;
                    ScrollBarState_Dtor(&t, 2);
                    int c = BattleHud_CountSupport(battleHud->supportKind);
                    ScrollBar_SetupEx(&battleHud->scrollBar, 126.0f, c * 21, 0xFF92C928, c, 0xFF293E00, 0, 14);
                } else {
                    ScrollBarState t, r;
                    ScrollBarState_Assign(&r, &battleHud->scrollBar.current);
                    t = r;
                    *old = t;
                    ScrollBarState_Dtor(&t, 2);
                    ScrollBarState_Copy(
                        &battleHud->scrollBar.current, &battleHud->scrollStates[battleHud->supportKind]);
                }
            } else if (Hit(8)) {
                bool err = false, ok = false;
                if (BattleHud_CountSupport(battleHud->supportKind) > 0) {
                    bool done = false;
                    if (battleHud->supportKind == 0) {
                        Battle *battle = Battle_Get();
                        if (battle) {
                            BattleUnit *unit = At(battle->units, 0);
                            int id = Chara_GetSkill(unit->actor, battleHud->supportSkillSlot, 1, 0);
                            if (battleHud->supportCursor[battleHud->supportKind] != -1 && id != -1) {
                                bool over = false;
                                int cost = Skill_GetMpCost(id, unit->actor, false);
                                int can = 1;
                                if (SkillData_Get04(id) == 3)
                                    can = Battle_CanUseHougu(0);
                                if (can) {
                                    SpendMp(battle, -Battle_GetCmdMpCost(battle, 0, battle->actionIdx));
                                    if (BattleCmd_IsHougu(AtI(battle->side[0].cmd, battle->actionIdx)) &&
                                        battle->side[0].houguCount > 0)
                                        battle->side[0].houguCount--;
                                }
                                if (BattleUnit_Mp(0) - cost < 0) {
                                    cost = 0;
                                    over = true;
                                }
                                if (can) {
                                    int kind = 0x20;
                                    if (SkillData_Get04(id) != 3)
                                        kind = (int)BattleCmd_FromSkillSlot((void *)battleHud->supportSkillSlot);
                                    PickCmd(battle, kind, over);
                                    done = true;
                                    SpendMp(battle, cost);
                                    g_SupportOpenHeld = 1;
                                    ok = true;
                                    if (SkillData_Get04(id) == 3)
                                        battle->side[0].houguCount++;
                                } else {
                                    err = true;
                                }
                            }
                        }
                    } else if (battleHud->supportKind == 1) {
                        Battle *battle = Battle_Get();
                        if (battle) {
                            BattleUnit *unit = At(battle->units, 2);
                            if (unit) {
                                int id = Master_GetEquipSkill(
                                    unit->actor, battleHud->supportCursor[battleHud->supportKind], 0);
                                if (id != -1 && Skill_TryPayMp(id, unit->actor, false) && !Skill_IsBlocked(id)) {
                                    UseSupport(battle, 1, -1, -1, id);
                                    done = true;
                                    ok = true;
                                } else {
                                    err = true;
                                }
                            }
                        }
                    } else if (battleHud->supportKind == 2) {
                        if (Flag_Get(FLAG_ITEMS_LOCKED)) {
                            err = true;
                        } else {
                            ItemParam *it = (ItemParam *)Item_GetOwnedInCategory(
                                battleHud->supportCursor[battleHud->supportKind], 0, 0);
                            if (it) {
                                Battle *battle = Battle_Get();
                                if (battle)
                                    UseSupport(battle, 0, it->category, it->id, -1);
                                done = true;
                                ok = true;
                            }
                        }
                    }
                    if (done) {
                        Layout_PlayMotion(&battleHud->supportLayout, 7, 1, 0);
                        Pad_Clear((PadRepeat *)&g_Pad);
                    }
                } else {
                    err = true;
                }
                if (ok)
                    Play(3, true);
                else if (err)
                    Play(7, true);
            } else {
                int old = battleHud->supportCursor[battleHud->supportKind];
                BattleHud_UpdateListCursor((void *)battleHud->supportKind,
                    &battleHud->supportCursor[battleHud->supportKind], &battleHud->supportRow[battleHud->supportKind]);
                if (battleHud->supportKind == 0) {
                    int rows = Clamp(Battle_CountUnitSkills(0), 0, 6);
                    unsigned int bj = 0;
                    BattleUnit *unit = 0;
                    Battle *battle = Battle_Get();
                    if (battle)
                        unit = At(battle->units, 0);
                    const int act = unit ? (int)unit->actor : 0;
                    for (int i = 0; i < rows; bj++) {
                        int top = battleHud->supportCursor[battleHud->supportKind] -
                                  battleHud->supportRow[battleHud->supportKind];
                        int id = -1;
                        if (act)
                            id = Chara_GetSkill((Actor *)act, top + bj, 1, 0);
                        if (id != -1) {
                            if (battleHud->supportRow[battleHud->supportKind] == i) {
                                battleHud->supportSkillSlot = top + bj;
                                break;
                            }
                            i += 1;
                        }
                    }
                }
                int last = BattleHud_CountSupport(battleHud->supportKind) - 1;
                int cur = battleHud->supportCursor[battleHud->supportKind];
                if (cur != old) {
                    if (old < cur) {
                        if (cur == last)
                            ScrollBar_ToEnd(&battleHud->scrollBar);
                        else
                            ScrollBar_ScrollDown(&battleHud->scrollBar, 1);
                    } else if (cur == 0)
                        ScrollBar_ToTop(&battleHud->scrollBar);
                    else
                        ScrollBar_ScrollUp(&battleHud->scrollBar, 1);
                }
            }
        }
    } else if (battleHud->supportLayout.motion == 7) {
        if (Layout_IsMotionStop(&battleHud->supportLayout)) {
            BattleHud_OpenSupport(battleHud, false);
            for (int i = 0; i < 3; i++)
                battleHud->scrollStates[i].enabled = 0;
        }
    }
    if (BattleHud_CountSupport(battleHud->supportKind) > 0) {
        Vec2A p;
        p.x = 0.0f;
        p.y = battleHud->supportRow[battleHud->supportKind] * 21;
        Layout_SetPartOffset(&battleHud->supportLayout, 2, (const Vec2 *)&p);
    }
    int ia = 0x1F40072;
    int ib = 0x1F400BA;
    if (battleHud->supportKind == 0) {
        ia = 0x1F40070;
        ib = 0x1F400B8;
    } else if (battleHud->supportKind == 1) {
        ia = 0x1F40071;
        ib = 0x1F400B9;
    }
    Layout_SetPartNamed(&battleHud->supportLayout, s_btl_spt_00, ia);
    Layout_SetPartNamed(&battleHud->supportLayout, s_btl_spt_01, ib);
    Layout_Update(&battleHud->supportLayout);
    MenuIndicator_Update(&battleHud->indicator);
    ScrollBar_Update(&battleHud->scrollBar);
}
