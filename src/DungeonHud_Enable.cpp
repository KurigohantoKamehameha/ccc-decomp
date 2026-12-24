extern "C" int g_DungeonHud;
extern "C" int Task_SetEnabled(int, int);

extern "C" void DungeonHud_Enable(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    Task_SetEnabled(g_DungeonHud, 0x1);
    return;
}
