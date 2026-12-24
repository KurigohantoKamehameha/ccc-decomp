#include "game/battle_cmd_funcs.h"
#include "game/battle_funcs.h"

extern "C" {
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

inline BattleCmds *At(int i, BattleCmds *c)
{
    return (BattleCmds *)(i + (int)c);
}

inline int Pick3(int id, BattleCmds *c, int i)
{
    if (BattleCmd_IsSkill(id))
        return 1;
    if (At(i, c)->strong[0])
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
}
