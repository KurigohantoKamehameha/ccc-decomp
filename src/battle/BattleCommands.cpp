#include "game/ref.h"
#include "game/addr.h"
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
    battle->phase = 4;
    int done = 0;
    if (BattleHud_IsCmdPanelReady(battle->hud)) {
        done = Battle_UpdateCmdSelect(battle);
        if (done && !BattleEffect_IsCommonLoaded())
            done = 0;
    }
    return done;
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
            Addr actor = (Addr)unit->actor;
            int value = Chara_GetSkill((Actor *)actor, action, 1, 0);
            result = Skill_GetMpCost(value, (Actor *)actor, 0);
        }
    }
    return result;
}

void Battle_RollHiddenCmds(Battle *battle, int side)
{
    if (battle->units[side]) {
        int shownCount = InfoRank_RollShownCount(Battle_GetInfoRank(battle, side, 3, 0));
        int ids[6];
        ids[0] = 0;
        ids[1] = 1;
        ids[2] = 2;
        ids[3] = 3;
        ids[4] = 4;
        ids[5] = 5;
        Battle_PickShownCmds(battle, side, ids, shownCount);
        Rng rng;
        for (int j = 0; j < 6; j++) {
            battle->side[side].used[j] = 1;
            for (int shown = 0; shown < shownCount; shown++)
                if (j == ids[shown]) {
                    battle->side[side].used[j] = 0;
                    break;
                }
            bool isHidden = 0;
            if (battle->side[side].used[j])
                isHidden = rng.Next() % 100 < 51;
            battle->side[side].hiddenRolls[j] = isHidden;
        }
    }
}

void Battle_PickShownCmds(Battle *battle, int side, int *out, int wanted)
{
    BattlePattern pattern = battle->side[side].pattern;
    bool used[6];
    used[0] = 0;
    used[1] = 0;
    used[2] = 0;
    used[3] = 0;
    used[4] = 0;
    used[5] = 0;
    bool picked[6];
    picked[0] = 0;
    picked[1] = 0;
    picked[2] = 0;
    picked[3] = 0;
    picked[4] = 0;
    picked[5] = 0;
    int checked = 0;
    for (int i = 0; i < 6; i++)
        out[i] = -1;
    Rng rng;
    int pos = 0;
    while (wanted > 0) {
        int best = 0;
        for (int i = 0; i < 6; i++)
            if (!used[i] && best < pattern.rates[i])
                best = pattern.rates[i];
        int candidateCount = 0;
        int candidates[6];
        for (int i = 0; i < 6; i++) {
            if (!used[i] && best == pattern.rates[i]) {
                if (pattern.rates[i] >= rng.Next() % 100) {
                    candidates[candidateCount++] = i;
                    picked[i] = 1;
                }
                used[i] = 1;
                checked++;
            }
        }
        if (candidateCount > 0) {
            Random_ShuffleInts(candidates, candidateCount);
            for (int i = 0; i < candidateCount; i++) {
                out[pos] = candidates[i];
                pos++;
                if (--wanted <= 0)
                    break;
            }
        }
        if (checked >= 6) {
            if (wanted <= 0)
                break;
            int restCount = 0;
            int rest[6];
            for (int i = 0; i < 6; i++)
                if (used[i] && !picked[i])
                    rest[restCount++] = i;
            if (restCount > 0) {
                Random_ShuffleInts(rest, restCount);
                for (int i = 0; i < restCount; i++) {
                    out[pos] = rest[i];
                    pos++;
                    if (--wanted <= 0)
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
    // Original bug: unit is read here, but tested against 0 only further down.
    int id = unit->infoRank;
    int n;
    if (id != -1) {
        n = id;
        if (!skipBonus && !Save_GetDifficulty() && id > 0 && id < 9)
            n = id + 1;
        n = Clamp(n, 0, 9);
    } else if (unit) {
        int charaId = unit->charaId, c = unit->kind;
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
        n = Chara_GetInfoRank(charaId, c, o, maximum, skipBonus);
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

void Battle_ResetCmds(Battle *battle)
{
    BattleUnitArray &unitArray = battle->unitArray;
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
        int hp = 0;
        int exists = unitArray.At(i) != 0;
        if (exists) {
            BattleUnit *unit = unitArray.At(i);
            hp = Chara_GetHp(unit->actor);
        }
        battle->side[i].startHp = hp;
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
        BattleUnit *unit = unitArray.At(i);
        if (unit) {
            unit->AddTurnDamage();
            memset(&unit->hasTickResult, 0, 0x10);
            if (i < 2 && unit->HasAilment(8)) {
                int ailmentValue = unit->ailmentValue;
                Rng rng;
                for (int j = 0; j < 6; j++)
                    battle->side[i].paralyzed[j] = rng.Next() % 100 <= ailmentValue;
            } else if (i == 0 && unit->HasAilment(0x40))
                Battle_RollExtraSkills(battle, unit->ailmentValue);
        }
    }
    for (int i = 0; i < 6; i++)
        battle->actions[i] = -1;
}

inline BattleUnit *At(REF(BattleUnit) * u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

void Battle_ResolveRandomCmds(Battle *battle, int side)
{
    BattleUnit *unit;
    for (int i = 0; i < 6; i++) {
        unsigned char done = battle->side[side].used[i];
        int cmd = battle->side[side].cmd[i];
        if (!done) {
            if (cmd == 4 || cmd == 7 || cmd == 0xD || cmd == 0x10 || cmd == 0xA) {
                battle->side[side].cmd[i] = 1;
                cmd = 1;
            } else if (cmd == 5 || cmd == 8 || cmd == 0xE || cmd == 0x11 || cmd == 0xB) {
                battle->side[side].cmd[i] = 2;
                cmd = 2;
            } else if (cmd == 6 || cmd == 9 || cmd == 0xF || cmd == 0x12 || cmd == 0xC) {
                battle->side[side].cmd[i] = 3;
                cmd = 3;
            }
        }
        if (cmd == 0x13)
            battle->side[side].cmd[i] = BattleCmd_PickRandom(0, 0);
        else if (cmd == 0x14) {
            int result;
            if (i == 0 || BattleCmd_IsSkill(battle->side[side].cmd[i - 1]))
                result = BattleCmd_PickRandom(0, 0);
            else
                result = BattleCmd_PickRandom(1, battle->side[side].cmd[i - 1]);
            battle->side[side].cmd[i] = result;
        } else if (cmd == 0x22) {
            unit = At(battle->units, side);
            battle->side[side].cmd[i] = Chara_PickSkillCmd(unit->actor, 0);
        } else if (cmd == 0x23) {
            unit = At(battle->units, side);
            battle->side[side].cmd[i] = Chara_PickSkillCmd(unit->actor, 1);
        } else if (cmd == 0x24) {
            unit = At(battle->units, side);
            battle->side[side].cmd[i] = Chara_PickSkillCmd(unit->actor, 2);
        } else if (cmd == 0x25 || cmd == 0x26 || cmd == 0x27) {
            int previous = i != 0 ? battle->side[side].cmd[i - 1] : 0;
            bool result;
            if (i == 0)
                result = true;
            else if (previous == 4 || previous == 7 || previous == 0xD || previous == 0x10 || previous == 0xA)
                result = true;
            else if (previous == 5 || previous == 8 || previous == 0xE || previous == 0x11 || previous == 0xB)
                result = true;
            else if (previous == 6 || previous == 9 || previous == 0xF || previous == 0x12 || previous == 0xC)
                result = true;
            else if (BattleCmd_IsSkill(previous))
                result = true;
            else {
                result = false;
                battle->side[side].cmd[i] = previous;
            }
            if (result) {
                if (battle->side[side].cmd[i] == 0x25)
                    battle->side[side].cmd[i] = 1;
                else if (battle->side[side].cmd[i] == 0x26)
                    battle->side[side].cmd[i] = 2;
                else if (battle->side[side].cmd[i] == 0x27)
                    battle->side[side].cmd[i] = 3;
            }
        } else if (cmd == 0x28 || cmd == 0x29 || cmd == 0x2A) {
            Rng rng;
            int result = rng.Next() % 2;
            if (battle->side[side].cmd[i] == 0x28)
                battle->side[side].cmd[i] = result == 0 ? 2 : 1;
            else if (battle->side[side].cmd[i] == 0x29)
                battle->side[side].cmd[i] = result == 0 ? 2 : 3;
            else if (battle->side[side].cmd[i] == 0x2A)
                battle->side[side].cmd[i] = result == 0 ? 1 : 3;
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

inline void ClearSupportMark(BattleHud *hud, int i)
{
    hud->supportMarks[i].on = 0;
    hud->supportMarks[i].time = 0;
}

inline bool IsSupportOpen(const BattleHud *self)
{
    return self->supportFlags & HUD_SUPPORT_OPEN;
}

inline bool IsCirclePressed(const Pd &pad)
{
    return pad.pressed6 == 0;
}

inline bool IsCrossPressed(const Pd &pad)
{
    return pad.pressed9 == 0;
}

inline void PlayHudSe(int id, bool isCommon = true)
{
    Sound_PlaySeIndex(g_Sound, id, isCommon, 0, 0x7F, 0x40);
}

inline void AddTo(int &total, int amount)
{
    total += amount;
}

inline int AtLeastZero(int value)
{
    int result = 0;
    bool negative = value < 0;
    if (!negative)
        result = value;
    return result;
}

int Battle_UpdateCmdSelect(Battle *battle)
{
    int result = 0;
    if (!battle->hud)
        return result;
    if (BattleHud_IsCmdPanelDone(battle->hud))
        return 1;
    if (battle->hud->cmdPanelKind == 3)
        return result;
    switch (battle->cmdSelectStep) {
    case 0:
        if (IsCirclePressed((*(Pd *)&g_Pad))) {
            if (battle->actionIdx >= 6)
                PlayHudSe(7);
            else if (Battle_IsFoeFlagged() == 1 && !IsSupportOpen(battle->hud)) {
                BattleHud_OpenDialog(battle->hud);
                battle->cmdSelectStep++;
                return result;
            } else if (!Battle_IsFoeFlagged() && !IsSupportOpen(battle->hud))
                PlayHudSe(7);
        }
        break;
    case 1:
        int answer = BattleHud_GetDialogResult(battle->hud);
        if (answer > 0) {
            battle->resultFlags |= BATTLE_ESCAPE_CHOSEN;
            Battle_Finish(battle);
            return 1;
        }
        if (answer < 0)
            battle->cmdSelectStep = 0;
        return result;
    }
    int *actionIdx = &battle->actionIdx;
    bool unchanged = false;
    bool finished = false;
    int cost = 0;
    if (*actionIdx >= 6) {
        if (IsCrossPressed((*(Pd *)&g_Pad)) && !IsSupportOpen(battle->hud)) {
            BattleHud_OpenCmdPanel(battle->hud, 3, 1, 0, 1);
            for (int i = 0; i < 6; i++)
                Battle_ResolveFoeCmd(battle, ((int *)&battle->side), (BattleCmds *)&battle->side[1].cmd[0], i);
            PlayHudSe(4);
        } else
            unchanged = 1;
    } else {
        int moved = 0;
        if (!IsSupportOpen(battle->hud))
            moved = Battle_TryChangeCmd(battle, cost, ((int *)&battle->side), *actionIdx);
        if (moved)
            *actionIdx += moved;
        else
            unchanged = 1;
        if (*actionIdx >= 6) {
            finished = 1;
            BattleHud_OpenCmdPanel(battle->hud, 2, 1, 0, 1);
        }
    }
    if (unchanged && Pad_IsFastRepeat((PadRepeat *)((Pd *)&g_Pad), 0xA) && !IsSupportOpen(battle->hud)) {
        if (*actionIdx < 6) {
            if (*actionIdx == 0 && ((Iv *)&((Iv *)battle)->v[*actionIdx])->v[0x41] == 0) {
                if (battle->side[0].supportAction == *actionIdx && ((Iv *)battle)->v[0x7F] != -1)
                    PlayHudSe(5);
            } else
                PlayHudSe(5);
            if (BattleCmd_IsHougu(battle->side[0].cmd[*actionIdx])) {
                if (battle->side[0].houguCount > 0)
                    battle->side[0].houguCount--;
            }
            cost = Battle_GetCmdMpCost(battle, cost, *actionIdx);
            Battle *current = Battle_Get();
            if (current)
                AddTo(current->side[0].mpUsed, -cost);
            battle->side[0].cmd[*actionIdx] = 0;
            if (battle->side[0].supportAction == *actionIdx)
                ((Iv *)battle)->v[0x7F] = -1;
            ClearSupportMark(battle->hud, *actionIdx);
        }
        *actionIdx = *actionIdx - 1;
        *actionIdx = AtLeastZero(*actionIdx);
        if (*actionIdx == 5) {
            BattleHud_OpenCmdPanel(battle->hud, 2, 1, 1, 1);
            PlayHudSe(5);
        }
    }
    if (*actionIdx >= 6 && finished) {
        *actionIdx = 6;
        battle->side[0].pickedCmd = 0;
    }
    return result;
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
    return (BattleCmds *)(i + (Addr)battleCmds);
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
    if (At(i, cmds)->used[0]) {
        int flags = 0;
        int again = 0;
        if (BattleCmd_IsReadWinOrLose(cmds->cmd[i])) {
            flags = Pick3(foe[i], cmds, i);
        } else if (BattleCmd_IsReadWin(cmds->cmd[i])) {
            flags = Pick(foe[i], 2);
        } else if (BattleCmd_IsReadEven(cmds->cmd[i])) {
            flags = Pick(foe[i], 8);
        } else if (BattleCmd_IsRandom(cmds->cmd[i])) {
            again = 1;
        } else if (BattleCmd_IsRandomAfterPrev(cmds->cmd[i])) {
            if (i == 0 || BattleCmd_IsSkill(cmds->cmd[i - 1]))
                again = 1;
            else
                cmds->cmd[i] = BattleCmd_PickRandom(1, cmds->cmd[i - 1]);
        }
        if (again)
            cmds->cmd[i] = BattleCmd_PickRandom(0, 0);
        if (flags & 1) {
            int kind = 1;
            if (BattleCmd_IsReadWinOrLose(cmds->cmd[i]))
                kind = 1;
            else if (BattleCmd_IsReadWin(cmds->cmd[i]))
                kind = 2;
            else if (BattleCmd_IsReadEven(cmds->cmd[i]))
                kind = 3;
            cmds->cmd[i] -= kind * 3;
        } else if (flags & 2) {
            cmds->cmd[i] = BattleCmd_GetMatchup(foe[i], 0);
        } else if (flags & 4) {
            cmds->cmd[i] = BattleCmd_GetMatchup(foe[i], 1);
        } else if (flags & 8) {
            cmds->cmd[i] = BattleCmd_GetMatchup(foe[i], 2);
        }
    }
}

int Battle_IsThirdInChain(Battle *battle, int side)
{
    int index = battle->side[side].chainCount - 1;
    int first = 0;
    if (index < first)
        index = first;
    return index % 3 >= 2;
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
    UAddr usedAddress = (UAddr)sides[index].used;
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
        if (!HasFlag(battle, BATTLE_FOE_HOUGU_COUNTED) && HasFlag(battle, BATTLE_FOE_CHARGE_BROKEN)) {
            battle->timeFlags |= BATTLE_FOE_HOUGU_COUNTED;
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
    int action = BattleUnit_GetActionForCmd(unit, command, variant);
    unit->actionAtk = BattleUnit_GetAtkForAction(unit, action);
    return action;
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
    battle->cmdRollFrame++;
    if (battle->cmdRollFrame >= battle->cmdRollFrames) {
        battle->cmdRollFrame = 0;
        return 1;
    }
    return 0;
}

inline bool Bt(const int (*f)[3], int i, int n)
{
    int w, k;
    Flag_Split(n, &w, &k);
    return (f[i][w] & (1 << k)) != 0;
}

inline bool Any(BattleUnit *unit)
{
    int n = 0;
    const int (*f)[3] = (const int (*)[3])(unit->effects);
    for (int i = 0; i < 7; i++)
        if (Bt(f, i, 0x15))
            n++;
    return n > 0;
}

inline int Judge(int *cmds)
{
    int winner;
    if (cmds[0] == 1) {
        switch (cmds[1]) {
        case 1:
            return 2;
        case 3:
            return 1;
        case 0:
        case 2:
            return 0;
        }
        return 0;
    } else if (cmds[0] == 2) {
        switch (cmds[1]) {
        case 0:
        case 3:
            return 0;
        case 1:
            return 1;
        case 2:
            return 2;
        }
        return 0;
    } else if (cmds[0] == 3) {
        switch (cmds[1]) {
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
        winner = -1;
        if (cmds[0] == 0) {
            winner = cmds[1] == 0 ? -1 : 1;
        }
    }
    return winner;
}

int Battle_JudgeCmds(Battle *battle, int *cmds)
{
    REF(BattleUnit) *units = battle->units;
    if (Any(units[0]))
        return 0;
    if (Any(units[1]))
        return 1;
    if (BattleCmd_IsSkill(cmds[0]) && BattleCmd_IsSkill(cmds[1]))
        return -1;
    if (BattleCmd_IsSkill(cmds[0])) {
        if (cmds[1] == 0)
            return -1;
        return 1;
    }
    if (BattleCmd_IsSkill(cmds[1])) {
        if (cmds[0] == 0)
            return -1;
        return 0;
    }
    return Judge(cmds);
}

inline int At2(int *values, int i)
{
    return values[i];
}

void Battle_JudgeNextCmds(Battle *battle)
{
    int next = battle->actionIdx + 1;
    BattleUnit *unit;
    int nextCmds[2];
    int last = next >= 6;
    if (!(battle->stateFlags & BATTLE_STEP_UNIT_ACTIONS) || last)
        return;
    unsigned char hit;
    int i = 0;
    int *cmds = battle->actions;
    for (; i < 2; i += 1) {
        if (Battle_IsThirdInChain(battle, i))
            return;
        if (At2(cmds, battle->actionIdx) == 7)
            return;
        if (At2(cmds, battle->actionIdx) == 8)
            return;
        if (BattleCmd_IsSkill(battle->side[i].cmd[battle->actionIdx]))
            return;
        unit = At(battle->units, i);
        if (unit->HasCond(UNIT_COND_ACTION_LANDS) && BattleUnit_IsAtNextCmdFrame(unit)) {
            int other = i == 0;
            if (battle->unitFlags[other] & UNIT_ACTION_GUARDS)
                return;
            if (!BattleUnit_IsAlive(At(battle->units, other)))
                return;
            nextCmds[i] = battle->side[i].cmd[next];
            nextCmds[other] = battle->side[other].cmd[next];
            if (BattleCmd_IsSkill(nextCmds[i]) || BattleCmd_IsSkill(nextCmds[other])) {
                hit = 0;
                if (Battle_JudgeSkills(battle, nextCmds, battle->actionIdx, &hit) != -1 || hit == 1)
                    return;
            }
            bool wins = 0;
            if (!Battle_IsUnitUp(battle, other, next))
                wins = 1;
            else {
                battle->judgeResult = Battle_JudgeCmds(battle, nextCmds);
                if (i == 0) {
                    if (battle->judgeResult == 0)
                        wins = 1;
                } else if (i == 1 && battle->judgeResult == 1)
                    wins = 1;
            }
            if (wins) {
                if (i == 0)
                    battle->winFlags |= BATTLE_PLAYER_WINS_NEXT;
                else
                    battle->winFlags |= BATTLE_FOE_WINS_NEXT;
            } else {
                if (i == 0)
                    battle->winFlags |= BATTLE_PLAYER_FAILS_NEXT;
                else
                    battle->winFlags |= BATTLE_FOE_FAILS_NEXT;
            }
        }
    }
}
