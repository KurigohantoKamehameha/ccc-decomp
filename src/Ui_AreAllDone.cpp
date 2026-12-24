#include "game/funcs.h"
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
int Osioki_IsBusy(void);
int DayResult_GetState(void);
int Choice_IsActive(void);
int Poem_IsOpen(void);

s32 Ui_AreAllDone(void)
{
    if ((Poem_IsOpen() == 0) && (NameEntry_IsDone() == 0) && (SvtSelect_IsDone() != 0) && (DayResult_GetState() == 0) &&
        (Sg_IsDone() != 0) && (SgDir_IsDone() != 0) && (DayEnd_IsDone() != 0) && (Advice_IsDone() != 0) &&
        (Progress_IsDone() != 0) && (Reizyu_IsDone() == 0) && (StaffRoll_IsDone() != 0) && (Choice_IsActive() == 0) &&
        (Osioki_IsBusy() == 0)) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
