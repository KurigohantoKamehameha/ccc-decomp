extern "C" {
struct Cmds { int cmd[6]; int f18[6]; unsigned char used[6]; unsigned char strong[6]; };
int BattleCmd_IsReadWinOrLose(int);
int BattleCmd_IsReadWin(int);
int BattleCmd_IsReadEven(int);
int BattleCmd_IsRandom(int);
int BattleCmd_IsRandomAfterPrev(int);
int BattleCmd_IsSkill(int);
int BattleCmd_PickRandom(int, int);
int BattleCmd_GetMatchup(int, int);
inline int Pick(int id, int other) { if (BattleCmd_IsSkill(id)) return 1; return other; }
inline Cmds *At(int i, Cmds *c) { return (Cmds *)(i + (int)c); }
inline int Pick3(int id, Cmds *c, int i) { if (BattleCmd_IsSkill(id)) return 1; if (At(i, c)->strong[0]) return 2; return 4; }
void Battle_ResolveFoeCmd(void *, int *foe, Cmds *c, int i)
{
    if (At(i, c)->used[0]) {
        int flags = 0;
        int again = 0;
        if (BattleCmd_IsReadWinOrLose(c->cmd[i])) {
            flags = Pick3(foe[i], c, i);
        } else if (BattleCmd_IsReadWin(c->cmd[i])) {
            flags = Pick(foe[i], 2);
        } else if (BattleCmd_IsReadEven(c->cmd[i])) {
            flags = Pick(foe[i], 8);
        } else if (BattleCmd_IsRandom(c->cmd[i])) {
            again = 1;
        } else if (BattleCmd_IsRandomAfterPrev(c->cmd[i])) {
            if (i == 0 || BattleCmd_IsSkill(c->cmd[i - 1]))
                again = 1;
            else
                c->cmd[i] = BattleCmd_PickRandom(1, c->cmd[i - 1]);
        }
        if (again)
            c->cmd[i] = BattleCmd_PickRandom(0, 0);
        if (flags & 1) {
            int kind = 1;
            if (BattleCmd_IsReadWinOrLose(c->cmd[i]))
                kind = 1;
            else if (BattleCmd_IsReadWin(c->cmd[i]))
                kind = 2;
            else if (BattleCmd_IsReadEven(c->cmd[i]))
                kind = 3;
            c->cmd[i] -= kind * 3;
        } else if (flags & 2) {
            c->cmd[i] = BattleCmd_GetMatchup(foe[i], 0);
        } else if (flags & 4) {
            c->cmd[i] = BattleCmd_GetMatchup(foe[i], 1);
        } else if (flags & 8) {
            c->cmd[i] = BattleCmd_GetMatchup(foe[i], 2);
        }
    }
}
}
