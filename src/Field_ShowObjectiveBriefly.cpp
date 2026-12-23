typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
int func_088939A8(void);
void func_088939B4(void *);
int func_08893A44(void *);
extern s32 g_ObjectiveTimerState;
extern s32 g_ObjectiveTimerCount;
extern s32 g_ObjectiveTimerLimit;

void Field_ShowObjectiveBriefly(void) {
    s32 temp_v0;

    temp_v0 = func_088939A8();
    if ((temp_v0 != 0) && (g_ObjectiveTimerState != 6) && (func_08893A44((void *) temp_v0) == 0)) {
        g_ObjectiveTimerCount = 0;
        g_ObjectiveTimerLimit = 0;
        g_ObjectiveTimerState = 6;
        func_088939B4(func_088939A8());
    }
}

#ifdef __cplusplus
}
#endif
