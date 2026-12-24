extern "C" int g_DungeonHud;
extern "C" int g_Sound;
extern "C" int DungeonLog_Clear(int);
extern "C" int Sound_StopVoice(int, int, int);

extern "C" void DungeonHud_ClearLog(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    DungeonLog_Clear(g_DungeonHud);
    Sound_StopVoice(g_Sound, 0x1, 0);
    return;
}
