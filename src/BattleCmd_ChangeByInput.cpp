struct BattleHud;
extern "C" {
extern int BattleCmd_IsPressed(int);
extern void BattleCmd_ReadInput(int *, int);

void BattleCmd_ChangeByInput(int *st, BattleHud *battleHud)
{
    int s = *st;
    if (s == 0)
        BattleCmd_ReadInput(st, (int)battleHud);
    else if (s == 1) {
        if (!BattleCmd_IsPressed(s))
            BattleCmd_ReadInput(st, (int)battleHud);
    } else if (s == 2) {
        if (!BattleCmd_IsPressed(s))
            BattleCmd_ReadInput(st, (int)battleHud);
    } else if (s == 3) {
        if (!BattleCmd_IsPressed(s))
            BattleCmd_ReadInput(st, (int)battleHud);
    }
}
}
