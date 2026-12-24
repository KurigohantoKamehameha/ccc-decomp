typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
s32 LoadWait_Create(M2C_UNK *);
M2C_UNK LoadWait_Open();
extern M2C_UNK LoadWaitState_vtable;

M2C_UNK **LoadWaitState_Ctor(M2C_UNK **arg0) {
    *arg0 = &LoadWaitState_vtable;
    if (LoadWait_Create(&LoadWaitState_vtable) != 0) {
        LoadWait_Open();
    }
    return arg0;
}

#ifdef __cplusplus
}
#endif
