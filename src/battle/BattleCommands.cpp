#include "game/battle.h"
#include "game/battle_cmd_funcs.h"
#include "game/battle_effect_funcs.h"
#include "game/battle_funcs.h"
#include "game/battle_hud.h"
#include "game/battle_hud_funcs.h"
#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_ids.h"
#include "game/flag_funcs.h"
#include "game/info_rank_funcs.h"
#include "game/libc_funcs.h"
#include "game/pad.h"
#include "game/pad_funcs.h"
#include "game/random_funcs.h"
#include "game/rng.h"
#include "game/save_funcs.h"
#include "game/skill_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

int Battle_UpdateCmdInput(Battle *battle)
{
    int var_s1;

    battle->phase = 4;
    var_s1 = 0;
    if (BattleHud_IsCmdPanelReady(battle->hud) != 0) {
        var_s1 = Battle_UpdateCmdSelect(battle);
        if ((var_s1 != 0) && (BattleEffect_IsCommonLoaded() == 0)) {
            var_s1 = 0;
        }
    }
    return var_s1;
}

int Battle_GetCmdMpCost(Battle *battle, int side, int slot)
{
    if (slot < 0 || slot >= 6)
        return 0;
    int command = battle->side[side].cmd[slot];
    int result = 0;
    if (BattleCmd_IsSkill(command) && !battle->side[side].freeCmds[slot]) {
        int action = BattleCmd_GetSkillSlot(command);
        if (action != -1) {
            BattleUnit *unit = Battle_UnitAt(battle->units, side);
            int actor = (int)unit->actor;
            int value = Chara_GetSkill((Actor *)actor, action, 1, 0);
            result = Skill_GetMpCost(value, (Actor *)actor, 0);
        }
    }
    return result;
}

void Battle_RollHiddenCmds(Battle *battle, int side)
{
    if (battle->units[side]) {
        int n = InfoRank_RollShownCount(Battle_GetInfoRank(battle, side, 3, 0));
        int ids[6];
        ids[0] = 0;
        ids[1] = 1;
        ids[2] = 2;
        ids[3] = 3;
        ids[4] = 4;
        ids[5] = 5;
        Battle_PickShownCmds(battle, side, ids, n);
        Rng g;
        for (int j = 0; j < 6; j++) {
            battle->side[side].used[j] = 1;
            for (int k = 0; k < n; k++)
                if (j == ids[k]) {
                    battle->side[side].used[j] = 0;
                    break;
                }
            bool x = 0;
            if (battle->side[side].used[j])
                x = g.Next() % 100 < 51;
            battle->side[side].hiddenRolls[j] = x;
        }
    }
}

struct PickShownCmdsRng {
    unsigned long s;

    PickShownCmdsRng() : s(rand()) {}

    unsigned short next()
    {
        s = s * 0x343FD + 0x269EC3;
        return (s >> 16) & 0x7FFF;
    }
};

void Battle_PickShownCmds(Battle *battle, int side, int *out, int n)
{
    BattlePattern c = battle->side[side].pattern;
    bool used[6];
    used[0] = 0;
    used[1] = 0;
    used[2] = 0;
    used[3] = 0;
    used[4] = 0;
    used[5] = 0;
    bool hit[6];
    hit[0] = 0;
    hit[1] = 0;
    hit[2] = 0;
    hit[3] = 0;
    hit[4] = 0;
    hit[5] = 0;
    int total = 0;
    for (int i = 0; i < 6; i++)
        out[i] = -1;
    PickShownCmdsRng g;
    int pos = 0;
    while (n > 0) {
        int best = 0;
        for (int i = 0; i < 6; i++)
            if (!used[i] && best < c.rates[i])
                best = c.rates[i];
        int k = 0;
        int cand[6];
        for (int i = 0; i < 6; i++) {
            if (!used[i] && best == c.rates[i]) {
                if (c.rates[i] >= g.next() % 100) {
                    cand[k++] = i;
                    hit[i] = 1;
                }
                used[i] = 1;
                total++;
            }
        }
        if (k > 0) {
            Random_ShuffleInts(cand, k);
            for (int i = 0; i < k; i++) {
                out[pos] = cand[i];
                pos++;
                if (--n <= 0)
                    break;
            }
        }
        if (total >= 6) {
            if (n <= 0)
                break;
            int m = 0;
            int rest[6];
            for (int i = 0; i < 6; i++)
                if (used[i] && !hit[i])
                    rest[m++] = i;
            if (m > 0) {
                Random_ShuffleInts(rest, m);
                for (int i = 0; i < m; i++) {
                    out[pos] = rest[i];
                    pos++;
                    if (--n <= 0)
                        break;
                }
            }
        }
    }
}

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

int Battle_GetInfoRank(Battle *battle, int i, int maximum, int skipBonus)
{
    BattleUnit *unit = battle->units[i];
    int id = unit->infoRank;
    int n;
    if (id != -1) {
        n = id;
        if (!skipBonus && !Save_GetDifficulty() && id > 0 && id < 9)
            n = id + 1;
        n = Clamp(n, 0, 9);
    } else if (unit) {
        int a = unit->charaId, c = unit->kind;
        int o = -1;
        if (i == 0) {
            BattleUnit *unit = battle->units[2];
            if (unit)
                o = unit->kind;
        } else if (i == 1) {
            BattleUnit *unit = battle->units[3];
            if (unit)
                o = unit->kind;
        }
        n = Chara_GetInfoRank(a, c, o, maximum, skipBonus);
    } else
        n = 6;
    return n;
}

int Battle_TryChangeCmd(Battle *owner, int action, int *values, int index)
{
    int value = values[index];
    int changed = 1;
    unsigned int slot = index;
    changed = 0;
    if (Battle_RollFoeCmd(owner, action, &value, index)) {
        BattleHud *hud = owner->hud;
        hud->supportMarks[index].on = 1;
        changed = 1;
        hud->supportMarks[index].time = 0;
    }
    values[slot] = value;
    return changed;
}

struct BattleUnitView : BattleUnit {
    bool Has(unsigned int m) const { return (ailmentFlags & m) != 0; }

    void Fold()
    {
        int d = turnDamage;
        turnDamage = 0;
        totalDamage += d;
    }
};

void Battle_ResetCmds(Battle *battle)
{
    BattleUnitArray &l = battle->unitArray;
    battle->actionIdx = 0;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 6; j++) {
            battle->side[i].cmd[j] = 0;
            battle->side[i].skillUsed[j] = 0;
            battle->side[i].used[j] = 0;
            battle->side[i].hiddenRolls[j] = 0;
            battle->side[i].results[j] = 0;
            battle->side[i].paralyzed[j] = 0;
            battle->side[i].freeCmds[j] = 0;
        }
        battle->side[i].extraAttackCount = 0;
        battle->side[i].chainCount = 0;
        int n = 0;
        int has = l.At(i) != 0;
        if (has) {
            BattleUnitView *unit = (BattleUnitView *)l.At(i);
            n = Chara_GetHp(unit->actor);
        }
        battle->side[i].startHp = n;
        battle->side[i].pickedCmd = 0;
        battle->side[i].cmdCount = 6;
        battle->side[i].mpUsed = 0;
        battle->side[i].houguCount = 0;
        battle->side[i].support.kind = -1;
        battle->side[i].support.category = -1;
        battle->side[i].support.item = -1;
        battle->side[i].support.skill = -1;
        battle->side[i].supportAction = -1;
    }
    for (int i = 0; i < 4; i++) {
        BattleUnitView *unit = (BattleUnitView *)l.At(i);
        if (unit) {
            unit->Fold();
            memset((&unit->hasTickResult), 0, 0x10);
            if (i < 2 && unit->Has(8)) {
                int p = unit->ailmentValue;
                Rng g;
                for (int j = 0; j < 6; j++)
                    battle->side[i].paralyzed[j] = g.Next() % 100 <= p;
            } else if (i == 0 && unit->Has(0x40))
                Battle_RollExtraSkills(battle, unit->ailmentValue);
        }
    }
    for (int i = 0; i < 6; i++)
        battle->actions[i] = -1;
}

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

void Battle_ResolveRandomCmds(Battle *battle, int idx)
{
    BattleUnit *unit;
    for (int i = 0; i < 6; i++) {
        unsigned char dn = battle->side[idx].used[i];
        int c = battle->side[idx].cmd[i];
        if (!dn) {
            if (c == 4 || c == 7 || c == 0xD || c == 0x10 || c == 0xA) {
                battle->side[idx].cmd[i] = 1;
                c = 1;
            } else if (c == 5 || c == 8 || c == 0xE || c == 0x11 || c == 0xB) {
                battle->side[idx].cmd[i] = 2;
                c = 2;
            } else if (c == 6 || c == 9 || c == 0xF || c == 0x12 || c == 0xC) {
                battle->side[idx].cmd[i] = 3;
                c = 3;
            }
        }
        if (c == 0x13)
            battle->side[idx].cmd[i] = BattleCmd_PickRandom(0, 0);
        else if (c == 0x14) {
            int r;
            if (i == 0 || BattleCmd_IsSkill(battle->side[idx].cmd[i - 1]))
                r = BattleCmd_PickRandom(0, 0);
            else
                r = BattleCmd_PickRandom(1, battle->side[idx].cmd[i - 1]);
            battle->side[idx].cmd[i] = r;
        } else if (c == 0x22) {
            unit = At(battle->units, idx);
            battle->side[idx].cmd[i] = Chara_PickSkillCmd(unit->actor, 0);
        } else if (c == 0x23) {
            unit = At(battle->units, idx);
            battle->side[idx].cmd[i] = Chara_PickSkillCmd(unit->actor, 1);
        } else if (c == 0x24) {
            unit = At(battle->units, idx);
            battle->side[idx].cmd[i] = Chara_PickSkillCmd(unit->actor, 2);
        } else if (c == 0x25 || c == 0x26 || c == 0x27) {
            int p = i != 0 ? battle->side[idx].cmd[i - 1] : 0;
            bool r;
            if (i == 0)
                r = true;
            else if (p == 4 || p == 7 || p == 0xD || p == 0x10 || p == 0xA)
                r = true;
            else if (p == 5 || p == 8 || p == 0xE || p == 0x11 || p == 0xB)
                r = true;
            else if (p == 6 || p == 9 || p == 0xF || p == 0x12 || p == 0xC)
                r = true;
            else if (BattleCmd_IsSkill(p))
                r = true;
            else {
                r = false;
                battle->side[idx].cmd[i] = p;
            }
            if (r) {
                if (battle->side[idx].cmd[i] == 0x25)
                    battle->side[idx].cmd[i] = 1;
                else if (battle->side[idx].cmd[i] == 0x26)
                    battle->side[idx].cmd[i] = 2;
                else if (battle->side[idx].cmd[i] == 0x27)
                    battle->side[idx].cmd[i] = 3;
            }
        } else if (c == 0x28 || c == 0x29 || c == 0x2A) {
            Rng g;
            int r = g.Next() % 2;
            if (battle->side[idx].cmd[i] == 0x28)
                battle->side[idx].cmd[i] = r == 0 ? 2 : 1;
            else if (battle->side[idx].cmd[i] == 0x29)
                battle->side[idx].cmd[i] = r == 0 ? 2 : 3;
            else if (battle->side[idx].cmd[i] == 0x2A)
                battle->side[idx].cmd[i] = r == 0 ? 1 : 3;
        }
    }
}

struct Pd {
    char _0[0x3C];
    int pressed6;
    char _1[0x14];
    int pressed9;
};

struct Iv {
    int v[256];
};

struct BattleHudView : BattleHud {
    void Clr(int i)
    {
        supportMarks[i].on = 0;
        supportMarks[i].time = 0;
    }

    bool On() const { return supportFlags & 1; }
};

inline bool P3C(const Pd &p)
{
    return p.pressed6 == 0;
}

inline bool P54(const Pd &p)
{
    return p.pressed9 == 0;
}

inline void Se(int n, bool c = true)
{
    Sound_PlaySeIndex((Sound *)g_Sound, n, c, 0, 0x7F, 0x40);
}

inline void Ad(int &a, int v)
{
    a += v;
}

inline int Low(int v)
{
    int r = 0;
    bool n = v < 0;
    if (!n)
        r = v;
    return r;
}

int Battle_UpdateCmdSelect(Battle *battle)
{
    int res = 0;
    if (!((BattleHudView *)battle->hud))
        return res;
    if (BattleHud_IsCmdPanelDone((BattleHudView *)battle->hud))
        return 1;
    if (((BattleHudView *)battle->hud)->cmdPanelKind == 3)
        return res;
    switch (battle->cmdSelectStep) {
    case 0:
        if (P3C((*(Pd *)&g_Pad))) {
            if (battle->actionIdx >= 6)
                Se(7);
            else if (Battle_IsFoeFlagged() == 1 && !((BattleHudView *)battle->hud)->On()) {
                BattleHud_OpenDialog((int)((BattleHudView *)battle->hud));
                battle->cmdSelectStep++;
                return res;
            } else if (!Battle_IsFoeFlagged() && !((BattleHudView *)battle->hud)->On())
                Se(7);
        }
        break;
    case 1:
        int r = BattleHud_GetDialogResult((BattleHudView *)battle->hud);
        if (r > 0) {
            battle->resultFlags |= 4;
            Battle_Finish((int)battle);
            return 1;
        }
        if (r < 0)
            battle->cmdSelectStep = 0;
        return res;
    }
    int *c = &battle->actionIdx;
    bool ok = false;
    bool top = false;
    int v = 0;
    if (*c >= 6) {
        if (P54((*(Pd *)&g_Pad)) && !((BattleHudView *)battle->hud)->On()) {
            BattleHud_OpenCmdPanel(((BattleHudView *)battle->hud), 3, 1, 0, 1);
            for (int i = 0; i < 6; i++)
                Battle_ResolveFoeCmd(battle, ((int *)&battle->side), (BattleCmds *)&battle->side[1].cmd[0], i);
            Se(4);
        } else
            ok = 1;
    } else {
        int d = 0;
        if (!((BattleHudView *)battle->hud)->On())
            d = Battle_TryChangeCmd(battle, v, ((int *)&battle->side), *c);
        if (d)
            *c += d;
        else
            ok = 1;
        if (*c >= 6) {
            top = 1;
            BattleHud_OpenCmdPanel(((BattleHudView *)battle->hud), 2, 1, 0, 1);
        }
    }
    if (ok && Pad_IsFastRepeat((PadRepeat *)((Pd *)&g_Pad), 0xA) && !((BattleHudView *)battle->hud)->On()) {
        if (*c < 6) {
            if (*c == 0 && ((Iv *)&((Iv *)battle)->v[*c])->v[0x41] == 0) {
                if (battle->side[0].supportAction == *c && ((Iv *)battle)->v[0x7F] != -1)
                    Se(5);
            } else
                Se(5);
            if (BattleCmd_IsHougu(battle->side[0].cmd[*c])) {
                if (battle->side[0].houguCount > 0)
                    battle->side[0].houguCount--;
            }
            v = Battle_GetCmdMpCost(battle, v, *c);
            Battle *b = Battle_Get();
            if (b)
                Ad(b->side[0].mpUsed, -v);
            battle->side[0].cmd[*c] = 0;
            if (battle->side[0].supportAction == *c)
                ((Iv *)battle)->v[0x7F] = -1;
            ((BattleHudView *)battle->hud)->Clr(*c);
        }
        *c = *c - 1;
        *c = Low(*c);
        if (*c == 5) {
            BattleHud_OpenCmdPanel(((BattleHudView *)battle->hud), 2, 1, 1, 1);
            Se(5);
        }
    }
    if (*c >= 6 && top) {
        *c = 6;
        battle->side[0].pickedCmd = 0;
    }
    return res;
}

struct BattleCmds {
    int cmd[6];
    int f18[6];
    unsigned char used[6];
    unsigned char strong[6];
};

inline int Pick(int id, int other)
{
    if (BattleCmd_IsSkill(id))
        return 1;
    return other;
}

inline BattleCmds *At(int i, BattleCmds *battleCmds)
{
    return (BattleCmds *)(i + (int)battleCmds);
}

inline int Pick3(int id, BattleCmds *battleCmds, int i)
{
    if (BattleCmd_IsSkill(id))
        return 1;
    if (At(i, battleCmds)->strong[0])
        return 2;
    return 4;
}

void Battle_ResolveFoeCmd(Battle *, int *foe, BattleCmds *cmds, int i)
{
    if (At(i, (BattleCmds *)cmds)->used[0]) {
        int flags = 0;
        int again = 0;
        if (BattleCmd_IsReadWinOrLose(((BattleCmds *)cmds)->cmd[i])) {
            flags = Pick3(foe[i], (BattleCmds *)cmds, i);
        } else if (BattleCmd_IsReadWin(((BattleCmds *)cmds)->cmd[i])) {
            flags = Pick(foe[i], 2);
        } else if (BattleCmd_IsReadEven(((BattleCmds *)cmds)->cmd[i])) {
            flags = Pick(foe[i], 8);
        } else if (BattleCmd_IsRandom(((BattleCmds *)cmds)->cmd[i])) {
            again = 1;
        } else if (BattleCmd_IsRandomAfterPrev(((BattleCmds *)cmds)->cmd[i])) {
            if (i == 0 || BattleCmd_IsSkill(((BattleCmds *)cmds)->cmd[i - 1]))
                again = 1;
            else
                ((BattleCmds *)cmds)->cmd[i] = BattleCmd_PickRandom(1, ((BattleCmds *)cmds)->cmd[i - 1]);
        }
        if (again)
            ((BattleCmds *)cmds)->cmd[i] = BattleCmd_PickRandom(0, 0);
        if (flags & 1) {
            int kind = 1;
            if (BattleCmd_IsReadWinOrLose(((BattleCmds *)cmds)->cmd[i]))
                kind = 1;
            else if (BattleCmd_IsReadWin(((BattleCmds *)cmds)->cmd[i]))
                kind = 2;
            else if (BattleCmd_IsReadEven(((BattleCmds *)cmds)->cmd[i]))
                kind = 3;
            ((BattleCmds *)cmds)->cmd[i] -= kind * 3;
        } else if (flags & 2) {
            ((BattleCmds *)cmds)->cmd[i] = BattleCmd_GetMatchup(foe[i], 0);
        } else if (flags & 4) {
            ((BattleCmds *)cmds)->cmd[i] = BattleCmd_GetMatchup(foe[i], 1);
        } else if (flags & 8) {
            ((BattleCmds *)cmds)->cmd[i] = BattleCmd_GetMatchup(foe[i], 2);
        }
    }
}

int Battle_IsThirdInChain(int arg0, int arg1)
{
    int new_var;
    int var_a0;
    var_a0 = (*((int *)(((signed char *)(arg0 + (arg1 * 0x10C))) + 0x1D4))) - 1;
    new_var = 0;
    if (var_a0 < new_var) {
        var_a0 = new_var;
    }
    return (var_a0 % 3) >= 2;
}

int Battle_HasHouguCmd(int index, unsigned char includeUsed)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return 0;
    int found = 0;
    int i = 0;
    BattleSide *sides = battle->side;
    int *commands = sides[index].cmd;
    unsigned int usedAddress = (unsigned int)sides[index].used;
    for (; i < 6; ++i, ++commands) {
        if (BattleCmd_IsHougu(*commands) && (includeUsed || !*(unsigned char *)(usedAddress + i))) {
            found = 1;
            break;
        }
    }
    return found;
}

static inline bool HasFlag(Battle *battle, int mask)
{
    return (battle->timeFlags & mask) != 0;
}

int Battle_HadHouguCmd(int index)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return 0;
    int found = 0;
    BattleUnit *unit = Battle_UnitAt(battle->units, index);
    if (unit->kind == CHARA_ARCHER_3) {
        if (!HasFlag(battle, 0x20) && HasFlag(battle, 0x10)) {
            battle->timeFlags |= 0x20;
            return 1;
        }
        return 0;
    }
    int i = 0;
    BattleSide *sides = battle->side;
    int *commands = sides[index].lastCmds;
    unsigned char *enabled = sides[index].prevSkillUsed;
    for (; i < 6; ++i, ++commands) {
        if (BattleCmd_IsHougu(*commands) && enabled[i]) {
            found = 1;
            break;
        }
    }
    return found;
}

int Battle_GetChain(Battle *battle)
{
    return battle->chain;
}

void Battle_SetChain(Battle *battle, int chain)
{
    battle->chain = chain;
}

void Battle_IncChain(Battle *battle)
{
    battle->chain = (battle->chain + 1);
}

int Battle_GetUnitActionForCmd(Battle *battle, int i, int command, int variant)
{
    BattleUnit *unit = Battle_UnitAt(battle->units, i);
    int r = BattleUnit_GetActionForCmd(unit, command, variant);
    unit->actionAtk = BattleUnit_GetAtkForAction(unit, r);
    return r;
}

void Battle_SetCmdRolling(Battle *battle, unsigned char cmdRolling)
{
    battle->cmdRolling = cmdRolling;
}

unsigned char Battle_IsCmdRolling(Battle *battle)
{
    return battle->cmdRolling;
}

void Battle_StartCmdRollTimer(Battle *battle, int cmdRollFrames)
{
    battle->cmdRollFrame = 0;
    battle->cmdRollFrames = cmdRollFrames;
}

int Battle_StepCmdRollTimer(Battle *battle)
{
    int temp_a1;

    temp_a1 = battle->cmdRollFrame + 1;
    battle->cmdRollFrame = temp_a1;
    if (temp_a1 >= battle->cmdRollFrames) {
        battle->cmdRollFrame = 0;
        return 1;
    }
    return 0;
}

struct Fl {
    int w[3];
};

inline bool Bt(const int (*f)[3], int i, int n)
{
    int w, k;
    Flag_Split(n, &w, &k);
    return (f[i][w] & (1 << k)) != 0;
}

inline bool Any(BattleUnit *unit)
{
    int n = 0;
    const int (*f)[3] = (const int (*)[3])((Fl *)unit->effects);
    for (int i = 0; i < 7; i++)
        if (Bt(f, i, 0x15))
            n++;
    return n > 0;
}

inline int Judge(int *c)
{
    int r;
    if (c[0] == 1) {
        switch (c[1]) {
        case 1:
            return 2;
        case 3:
            return 1;
        case 0:
        case 2:
            return 0;
        }
        return 0;
    } else if (c[0] == 2) {
        switch (c[1]) {
        case 0:
        case 3:
            return 0;
        case 1:
            return 1;
        case 2:
            return 2;
        }
        return 0;
    } else if (c[0] == 3) {
        switch (c[1]) {
        case 3:
            return 2;
        case 0:
        case 1:
            return 0;
        case 2:
            return 1;
        }
        return 0;
    } else {
        r = -1;
        if (c[0] == 0) {
            r = c[1] == 0 ? -1 : 1;
        }
    }
    return r;
}

int Battle_JudgeCmds(Battle *battle, int *c)
{
    BattleUnit **us = battle->units;
    if (Any(us[0]))
        return 0;
    if (Any(us[1]))
        return 1;
    if (BattleCmd_IsSkill(c[0]) && BattleCmd_IsSkill(c[1]))
        return -1;
    if (BattleCmd_IsSkill(c[0])) {
        if (c[1] == 0)
            return -1;
        return 1;
    }
    if (BattleCmd_IsSkill(c[1])) {
        if (c[0] == 0)
            return -1;
        return 0;
    }
    return Judge(c);
}

struct JudgeNextCmdsBattleUnitView : BattleUnit {
    bool Has() { return (condFlags & 0x10) != 0; }
};

inline JudgeNextCmdsBattleUnitView *At(JudgeNextCmdsBattleUnitView **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline int At2(int *c, int i)
{
    return c[i];
}

void Battle_JudgeNextCmds(Battle *battle)
{
    int next = battle->actionIdx + 1;
    JudgeNextCmdsBattleUnitView *m_u;
    int c[2];
    int last = next >= 6;
    if (!(battle->stateFlags & 2) || last)
        return;
    unsigned char hit;
    int i = 0;
    int *cmds = battle->actions;
    for (; i < 2; i += 1) {
        if (Battle_IsThirdInChain((int)battle, i))
            return;
        if (At2(cmds, battle->actionIdx) == 7)
            return;
        if (At2(cmds, battle->actionIdx) == 8)
            return;
        if (BattleCmd_IsSkill(battle->side[i].cmd[battle->actionIdx]))
            return;
        m_u = At((JudgeNextCmdsBattleUnitView **)battle->units, i);
        if (m_u->Has() && BattleUnit_IsAtNextCmdFrame(m_u)) {
            int o = i == 0;
            if (battle->unitFlags[o] & 0x20)
                return;
            if (!BattleUnit_IsAlive(At((JudgeNextCmdsBattleUnitView **)battle->units, o)))
                return;
            c[i] = battle->side[i].cmd[next];
            c[o] = battle->side[o].cmd[next];
            if (BattleCmd_IsSkill(c[i]) || BattleCmd_IsSkill(c[o])) {
                hit = 0;
                if (Battle_JudgeSkills(battle, c, battle->actionIdx, &hit) != -1 || hit == 1)
                    return;
            }
            bool win = 0;
            if (!Battle_IsUnitUp(battle, o, next))
                win = 1;
            else {
                battle->judgeResult = Battle_JudgeCmds(battle, c);
                if (i == 0) {
                    if (battle->judgeResult == 0)
                        win = 1;
                } else if (i == 1 && battle->judgeResult == 1)
                    win = 1;
            }
            if (win) {
                if (i == 0)
                    battle->winFlags |= 1;
                else
                    battle->winFlags |= 2;
            } else {
                if (i == 0)
                    battle->winFlags |= 4;
                else
                    battle->winFlags |= 8;
            }
        }
    }
}
