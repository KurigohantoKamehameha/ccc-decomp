extern void *g_DungeonHud, *g_Sound;
void func_088C1984(void *);
void DungeonHud_ClearMessages(void *);
void Sound_StopVoice(void *, int, int);
void func_088C0FA4(void)
{
    if (g_DungeonHud) {
        func_088C1984(g_DungeonHud);
        DungeonHud_ClearMessages(g_DungeonHud);
        Sound_StopVoice(g_Sound, 1, 0);
    }
}
