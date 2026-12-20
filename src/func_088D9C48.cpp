typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
int Advice_IsDone(void);
int NameEntry_IsDone(void);
int Progress_IsDone(void);
int func_08897A8C(void);
int Reizyu_IsDone(void);
int Sg_IsDone(void);
int SgDir_IsDone(void);
int SvtSelect_IsDone(void);
int StaffRoll_IsDone(void);
int DayEnd_IsDone(void);
int DayResult_GetState(void);
int func_088CC890(void);
int func_088D4628(void);
s32 func_088D9C48(void) {
    if ((func_088D4628() == 0) && (NameEntry_IsDone() == 0) && (SvtSelect_IsDone() != 0) && (DayResult_GetState() == 0) && (Sg_IsDone() != 0) && (SgDir_IsDone() != 0) && (DayEnd_IsDone() != 0) && (Advice_IsDone() != 0) && (Progress_IsDone() != 0) && (Reizyu_IsDone() == 0) && (StaffRoll_IsDone() != 0) && (func_088CC890() == 0) && (func_08897A8C() == 0)) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
