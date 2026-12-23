extern "C" {
struct Cmds { int cmd[6]; int f18[6]; unsigned char used[6]; unsigned char strong[6]; };
int func_088333BC(int);
int func_088333E0(int);
int func_0883344C(int);
int func_08833404(int);
int func_08833428(int);
int BattleCmd_IsSkill(int);
int BattleCmd_PickRandom(int, int);
int BattleCmd_GetMatchup(int, int);
inline int Pick(int id, int other) { if (BattleCmd_IsSkill(id)) return 1; return other; }
inline Cmds *At(int i, Cmds *c) { return (Cmds *)(i + (int)c); }
inline int Pick3(int id, Cmds *c, int i) { if (BattleCmd_IsSkill(id)) return 1; if (At(i, c)->strong[0]) return 2; return 4; }
void func_08837088(void *, int *foe, Cmds *c, int i)
{
    if (At(i, c)->used[0]) {
        int flags = 0;
        int again = 0;
        if (func_088333BC(c->cmd[i])) {
            flags = Pick3(foe[i], c, i);
        } else if (func_088333E0(c->cmd[i])) {
            flags = Pick(foe[i], 2);
        } else if (func_0883344C(c->cmd[i])) {
            flags = Pick(foe[i], 8);
        } else if (func_08833404(c->cmd[i])) {
            again = 1;
        } else if (func_08833428(c->cmd[i])) {
            if (i == 0 || BattleCmd_IsSkill(c->cmd[i - 1]))
                again = 1;
            else
                c->cmd[i] = BattleCmd_PickRandom(1, c->cmd[i - 1]);
        }
        if (again)
            c->cmd[i] = BattleCmd_PickRandom(0, 0);
        if (flags & 1) {
            int kind = 1;
            if (func_088333BC(c->cmd[i]))
                kind = 1;
            else if (func_088333E0(c->cmd[i]))
                kind = 2;
            else if (func_0883344C(c->cmd[i]))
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
