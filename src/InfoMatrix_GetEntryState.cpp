typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 InfoMatrix_GetIdEntryState(s8 *, s32, s32);
s32 InfoMatPop_IndexToId(s32);

s32 InfoMatrix_GetEntryState(s8 *arg0, s32 arg1) {
    if ((arg1 < 0) || (arg1 >= 3)) {
        return 0x30;
    }
    return InfoMatrix_GetIdEntryState(arg0, InfoMatPop_IndexToId(M2C_FIELD(arg0, s32 *, 0x1224)), arg1);
}

#ifdef __cplusplus
}
#endif
