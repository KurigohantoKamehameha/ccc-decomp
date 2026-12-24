#ifdef __cplusplus
extern "C" {
#endif
int DungeonNext_Get(void);
void DungeonNext_Show(void *);
int DungeonNext_IsShown(void *);
extern int g_ObjectiveTimerState;
extern int g_ObjectiveTimerCount;
extern int g_ObjectiveTimerLimit;

void Field_ShowObjectiveBriefly(void)
{
    int temp_v0;

    temp_v0 = DungeonNext_Get();
    if ((temp_v0 != 0) && (g_ObjectiveTimerState != 6) && (DungeonNext_IsShown((void *)temp_v0) == 0)) {
        g_ObjectiveTimerCount = 0;
        g_ObjectiveTimerLimit = 0;
        g_ObjectiveTimerState = 6;
        DungeonNext_Show((void *)DungeonNext_Get());
    }
}

#ifdef __cplusplus
}
#endif
