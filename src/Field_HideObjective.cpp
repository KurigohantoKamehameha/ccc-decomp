typedef int s32;
typedef unsigned int u32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
typedef double f64;
typedef long long s64;
typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
int DungeonNext_Get(void);
int DungeonNext_Hide(void *);
extern s32 g_ObjectiveTimerState;
extern s32 g_ObjectiveTimerCount;
extern s32 g_ObjectiveTimerLimit;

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
