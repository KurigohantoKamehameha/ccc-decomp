struct Battle;
extern "C" {
struct Cmds {
    int cmd[6];
    int f18[6];
    unsigned char used[6];
    unsigned char strong[6];
};

int BattleCmd_IsReadWinOrLose(int);
int BattleCmd_IsReadWin(int);
int BattleCmd_IsReadEven(int);
int BattleCmd_IsRandom(int);
int BattleCmd_IsRandomAfterPrev(int);
int BattleCmd_IsSkill(int);
int BattleCmd_PickRandom(int, int);
int BattleCmd_GetMatchup(int, int);

inline int Pick(int id, int other)
{
    if (BattleCmd_IsSkill(id))
        return 1;
    return other;
}

inline Cmds *At(int i, Cmds *c)
{
    return (Cmds *)(i + (int)c);
}

inline int Pick3(int id, Cmds *c, int i)
{
    if (BattleCmd_IsSkill(id))
        return 1;
    if (At(i, c)->strong[0])
        return 2;
    return 4;
}

void Battle_ResolveFoeCmd(Battle *, int *foe, Cmds *cmds, int i)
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
}
