extern "C" int g_DungeonHud;
extern "C" int DungeonLog_PushCharaMsg(int, int, int);

extern "C" void DungeonHud_PushCharaMsg(int p0)
{
    if (g_DungeonHud == 0) {
        return;
    }
    DungeonLog_PushCharaMsg(g_DungeonHud, p0, p0);
    return;
}
