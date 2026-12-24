extern "C" {
extern void *g_DungeonHud, *g_Sound;
void DungeonLog_Clear(void *);
void DungeonHud_ClearMessages(void *);
void Sound_StopVoice(void *, int, int);

void DungeonHud_ClearAllMessages(void)
{
    if (g_DungeonHud) {
        DungeonLog_Clear(g_DungeonHud);
        DungeonHud_ClearMessages(g_DungeonHud);
        Sound_StopVoice(g_Sound, 1, 0);
    }
}
}
