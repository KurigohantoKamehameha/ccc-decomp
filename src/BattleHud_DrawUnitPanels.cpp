#ifdef __cplusplus
extern "C" {
#endif
int BattleHud_DrawUnitPanel(int, int);

void BattleHud_DrawUnitPanels(int arg0)
{
    int var_s1;

    var_s1 = 0;
    do {
        BattleHud_DrawUnitPanel(arg0, var_s1);
        var_s1 += 1;
    } while (var_s1 < 2);
}

#ifdef __cplusplus
}
#endif
