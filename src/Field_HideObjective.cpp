#ifdef __cplusplus
extern "C" {
#endif
int DungeonNext_Get(void);
int DungeonNext_Hide(void *);
extern int g_ObjectiveTimerState;
extern int g_ObjectiveTimerCount;
extern int g_ObjectiveTimerLimit;

void Field_HideObjective(void)
{
    g_ObjectiveTimerCount = 0;
    g_ObjectiveTimerLimit = 0;
    g_ObjectiveTimerState = 0;
    DungeonNext_Hide((void *)DungeonNext_Get());
}

#ifdef __cplusplus
}
#endif
