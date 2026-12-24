extern "C" int g_DungeonHud;
extern "C" int DungeonLog_Push(int, int, int, int, int, int, int, int);

extern "C" void DungeonHud_PushLog(int p0, int p1, int p2, int p3, int p4)
{
    if (g_DungeonHud == 0) {
        return;
    }
    DungeonLog_Push(g_DungeonHud, p0, p1, p2, p3, p4, p2, p3);
    return;
}
