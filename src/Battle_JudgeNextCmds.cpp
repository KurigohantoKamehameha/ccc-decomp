#include "game/battle.h"
#include "game/battle_unit.h"
struct BattleUnitView : BattleUnit {
    bool Has() { return (condFlags & 0x10) != 0; }
};

extern "C" {
int Battle_IsThirdInChain(Battle *, int);
int BattleCmd_IsSkill(int);
int BattleUnit_IsAtNextCmdFrame(BattleUnitView *);
int BattleUnit_IsAlive(BattleUnitView *);
int Battle_JudgeSkills(Battle *, int *, int, unsigned char *);
int Battle_IsUnitUp(Battle *, int, int);
int Battle_JudgeCmds(Battle *, int *);
}
inline BattleUnitView *At(BattleUnitView **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline int At2(int *c, int i) { return c[i]; }
extern "C" void Battle_JudgeNextCmds(Battle *b)
{
    int next = b->actionIdx + 1;
    BattleUnitView *m_u;
    int c[2];
    int last = next >= 6;
    if (!(b->stateFlags & 2) || last)
        return;
    unsigned char hit;
    int i = 0;
    int *cmds = b->actions;
    for (; i < 2; i += 1) {
        if (Battle_IsThirdInChain(b, i))
            return;
        if (At2(cmds, b->actionIdx) == 7)
            return;
        if (At2(cmds, b->actionIdx) == 8)
            return;
        if (BattleCmd_IsSkill(b->side[i].cmd[b->actionIdx]))
            return;
        m_u = At((BattleUnitView **)b->units, i);
        if (m_u->Has() && BattleUnit_IsAtNextCmdFrame(m_u)) {
            int o = i == 0;
            if (b->unitFlags[o] & 0x20)
                return;
            if (!BattleUnit_IsAlive(At((BattleUnitView **)b->units, o)))
                return;
            c[i] = b->side[i].cmd[next];
            c[o] = b->side[o].cmd[next];
            if (BattleCmd_IsSkill(c[i]) || BattleCmd_IsSkill(c[o])) {
                hit = 0;
                if (Battle_JudgeSkills(b, c, b->actionIdx, &hit) != -1 || hit == 1)
                    return;
            }
            bool win = 0;
            if (!Battle_IsUnitUp(b, o, next))
                win = 1;
            else {
                b->judgeResult = Battle_JudgeCmds(b, c);
                if (i == 0) {
                    if (b->judgeResult == 0)
                        win = 1;
                } else if (i == 1 && b->judgeResult == 1)
                    win = 1;
            }
            if (win) {
                if (i == 0)
                    b->winFlags |= 1;
                else
                    b->winFlags |= 2;
            } else {
                if (i == 0)
                    b->winFlags |= 4;
                else
                    b->winFlags |= 8;
            }
        }
    }
}
