struct BattleHud;
#ifdef __cplusplus
extern "C" {
#endif
int BattleHud_DrawUnitPanel(int, int);

void BattleHud_DrawUnitPanels(BattleHud *battleHud)
{
    int var_s1;

    var_s1 = 0;
    do {
        BattleHud_DrawUnitPanel((int)battleHud, var_s1);
        var_s1 += 1;
    } while (var_s1 < 2);
}

#ifdef __cplusplus
}
#endif
