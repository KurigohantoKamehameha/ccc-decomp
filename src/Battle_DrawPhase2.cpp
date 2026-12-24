extern "C" unsigned char g_BattlePhase2Arg;
extern "C" int Battle_DrawPhase4(int, int);

extern "C" void Battle_DrawPhase2(int p0)
{
    if (g_BattlePhase2Arg == 0) {
        return;
    }
    Battle_DrawPhase4(p0, g_BattlePhase2Arg);
}
