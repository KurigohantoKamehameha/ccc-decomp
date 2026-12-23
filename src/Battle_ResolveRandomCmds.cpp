#include "game/battle.h"
#include "game/battle_unit.h"
extern "C" int rand(void);
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
extern "C" {



int BattleCmd_PickRandom(int, int); int BattleCmd_IsSkill(int); int Chara_PickSkillCmd(int, int);
inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
void Battle_ResolveRandomCmds(Battle *b, int idx)
{
    BattleUnit *u;
    for (int i = 0; i < 6; i++) {
        unsigned char dn = b->side[idx].used[i];
        int c = b->side[idx].cmd[i];
        if (!dn) {
            if (c == 4 || c == 7 || c == 0xD || c == 0x10 || c == 0xA) {
                b->side[idx].cmd[i] = 1;
                c = 1;
            } else if (c == 5 || c == 8 || c == 0xE || c == 0x11 || c == 0xB) {
                b->side[idx].cmd[i] = 2;
                c = 2;
            } else if (c == 6 || c == 9 || c == 0xF || c == 0x12 || c == 0xC) {
                b->side[idx].cmd[i] = 3;
                c = 3;
            }
        }
        if (c == 0x13)
            b->side[idx].cmd[i] = BattleCmd_PickRandom(0, 0);
        else if (c == 0x14) {
            int r;
            if (i == 0 || BattleCmd_IsSkill(b->side[idx].cmd[i - 1]))
                r = BattleCmd_PickRandom(0, 0);
            else
                r = BattleCmd_PickRandom(1, b->side[idx].cmd[i - 1]);
            b->side[idx].cmd[i] = r;
        } else if (c == 0x22) {
            u = At(b->units, idx);
            b->side[idx].cmd[i] = Chara_PickSkillCmd(((int)u->actor), 0);
        } else if (c == 0x23) {
            u = At(b->units, idx);
            b->side[idx].cmd[i] = Chara_PickSkillCmd(((int)u->actor), 1);
        } else if (c == 0x24) {
            u = At(b->units, idx);
            b->side[idx].cmd[i] = Chara_PickSkillCmd(((int)u->actor), 2);
        } else if (c == 0x25 || c == 0x26 || c == 0x27) {
            int p = i != 0 ? b->side[idx].cmd[i - 1] : 0;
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
                b->side[idx].cmd[i] = p;
            }
            if (r) {
                if (b->side[idx].cmd[i] == 0x25)
                    b->side[idx].cmd[i] = 1;
                else if (b->side[idx].cmd[i] == 0x26)
                    b->side[idx].cmd[i] = 2;
                else if (b->side[idx].cmd[i] == 0x27)
                    b->side[idx].cmd[i] = 3;
            }
        } else if (c == 0x28 || c == 0x29 || c == 0x2A) {
            Rng g;
            int r = g.next() % 2;
            if (b->side[idx].cmd[i] == 0x28)
                b->side[idx].cmd[i] = r == 0 ? 2 : 1;
            else if (b->side[idx].cmd[i] == 0x29)
                b->side[idx].cmd[i] = r == 0 ? 2 : 3;
            else if (b->side[idx].cmd[i] == 0x2A)
                b->side[idx].cmd[i] = r == 0 ? 1 : 3;
        }
    }
}
}
