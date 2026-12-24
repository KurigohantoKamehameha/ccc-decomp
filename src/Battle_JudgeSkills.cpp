#include "game/battle_unit.h"
#include "game/battle.h"
struct Ls { BattleUnit *u[4]; BattleUnit *At(int i) const { if (i < 0 || i >= 4) return 0; return u[i]; } bool Has(int i) const { return At(i) != 0; } };

extern "C" { int BattleCmd_IsSkill(int); int Battle_GetUnitActionForCmd(Battle *, int, int, int); void Flag_Split(int, int *, int *); int Chara_GetSkill(int, int, unsigned char, int); int BattleAction_GetSkillSlot(int); bool BattleUnit_CanUseSkill(BattleUnit *, int, int); int Chara_GetAgility(int); int SkillData_Get1C(int); int SkillData_Get1A(int); }
inline bool Bt(const int (*f)[3], int i, int n) { int w, k; Flag_Split(n, &w, &k); return (f[i][w] & (1 << k)) != 0; }
inline bool Any(const int *u, int f) { const int (*p)[3] = (const int (*)[3])u; int n = 0; for (int i = 0; i < 7; i++) if (Bt(p, i, f)) n++; return n > 0; }
extern "C" int Battle_JudgeSkills(Battle *battle, int *act, int slot, unsigned char *out)
{
    int res = -1;
    if (BattleCmd_IsSkill(act[0]) && BattleCmd_IsSkill(act[1])) {
        unsigned char ok[2];
        int sk[2];
        float pw[2];
        for (int i = 0; i < 2; i++) {
            ok[i] = 0;
            sk[i] = -1;
            pw[i] = 0.0f;
            BattleUnit *a;
            int m = Battle_GetUnitActionForCmd(battle, i, act[i], 0);
            int f = 0;
            if (i == 1 || (a = Battle_UnitAt(battle->units, i), Any(((int *)&a->effects), 0x1B)))
                f = 1;
            if (m == 0x1F) {
                a = Battle_UnitAt(battle->units, i);
                sk[i] = Chara_GetSkill(((int)a->actor), 0xA, f, 0);
            } else {
                int k = BattleAction_GetSkillSlot(m);
                a = Battle_UnitAt(battle->units, i);
                sk[i] = Chara_GetSkill(((int)a->actor), k, f, 0);
            }
            if (sk[i] != -1) {
                ok[i] = BattleUnit_CanUseSkill(Battle_UnitAt(battle->units, i), sk[i], slot);
                if (ok[i]) {
                    a = Battle_UnitAt(battle->units, i);
                    pw[i] = (float)(Chara_GetAgility(((int)a->actor)) * SkillData_Get1C(sk[i])) / 100.0f;
                } else
                    sk[i] = -1;
            }
        }
        if (sk[0] == 0x24 || sk[1] == 0x24) {
            for (int i = 0; i < 2; i++) {
                if (sk[i] == 0x24) {
                    int o = sk[i ? 0 : 1];
                    if (o == 0x196) {
                        res = i == 0 ? 0xB : 0xC;
                        break;
                    } else if (o == 0x157) {
                        ok[i] = 0;
                        battle->unitFlags[i] |= 2;
                    } else if (SkillData_Get1A(o)) {
                        res = i == 0 ? 9 : 0xA;
                        break;
                    } else {
                        ok[i] = 0;
                        battle->unitFlags[i] |= 2;
                    }
                }
            }
            if (res != -1)
                return res;
        }
        if (sk[0] == 0x157 || sk[1] == 0x157) {
            for (int i = 0; i < 2; i++) {
                if (sk[i] == 0x157) {
                    int o = sk[i ? 0 : 1];
                    if (o == 0x24) {
                        ok[i] = 0;
                        battle->unitFlags[i] |= 2;
                    } else if (o == 0x190 || o == 0x1AB) {
                        ok[i] = 0;
                        battle->unitFlags[i] |= 2;
                    } else if (SkillData_Get1A(o)) {
                        res = i == 0 ? 9 : 0xA;
                        break;
                    } else {
                        ok[i] = 0;
                        battle->unitFlags[i] |= 2;
                    }
                }
            }
            if (res != -1)
                return res;
        }
        if (ok[0]) {
            res = !ok[1] ? 5 : sk[0] == 0x2C ? 3 : sk[1] == 0x2C ? 4 : pw[0] < pw[1] ? 4 : 3;
        } else
            res = ok[1] ? 6 : -1;
    } else if (BattleCmd_IsSkill(act[0]) || BattleCmd_IsSkill(act[1])) {
        for (int i = 0; i < 2; i++) {
            if (BattleCmd_IsSkill(act[i])) {
                BattleUnit *a;
                const int *pf;
                int m = Battle_GetUnitActionForCmd(battle, i, act[i], 0);
                int f = 0;
                if (i == 1 || (a = Battle_UnitAt(battle->units, i), pf = ((int *)&a->effects), Any(pf, 0x1B)))
                    f = 1;
                int k;
                if (m == 0x1F) {
                    a = Battle_UnitAt(battle->units, i);
                    k = Chara_GetSkill(((int)a->actor), 0xA, f, 0);
                } else {
                    int m2 = BattleAction_GetSkillSlot(m);
                    a = Battle_UnitAt(battle->units, i);
                    k = Chara_GetSkill(((int)a->actor), m2, f, 0);
                }
                if (k != -1) {
                    if (k == 0x24 || k == 0x97 || k == 0x157) {
                        if (((act[i ? 0 : 1]) == 2 || (act[i ? 0 : 1]) == 3) && BattleUnit_CanUseSkill(Battle_UnitAt(battle->units, i), k, slot))
                            return i == 0 ? 7 : 8;
                        battle->unitFlags[i] |= 2;
                        *out = 1;
                        return -1;
                    }
                    if (BattleUnit_CanUseSkill(Battle_UnitAt(battle->units, i), k, slot)) {
                        if (SkillData_Get1A(k) == 1)
                            res = i == 0 ? 5 : 6;
                        else
                            res = i == 0 ? 3 : 4;
                    } else {
                        *out = 1;
                        res = -1;
                    }
                }
            }
        }
    }
    return res;
}
