typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK func_08804890(s32, s32, s32);
M2C_UNK Var_AddClamp(M2C_UNK, s32, M2C_UNK, M2C_UNK *);
M2C_UNK Money_Add(s32, s32);
s32 abs(s32);
extern M2C_UNK g_Save;
extern M2C_UNK D_7FFFFFFE;

void Shop_ApplyTransaction(void *arg0) {
    s32 temp_s1;

    if ((M2C_FIELD(arg0, s32 *, 4) >= 0) && (M2C_FIELD(arg0, s32 *, 8) >= 0)) {
        temp_s1 = M2C_FIELD(arg0, s32 *, 0) - M2C_FIELD(&g_Save, s32 *, 0x70);
        Money_Add(temp_s1, M2C_FIELD(&g_Save, s32 *, 0x70));
        func_08804890(M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8), M2C_FIELD(arg0, s32 *, 0xC));
        Var_AddClamp(0x50, abs(temp_s1), 0, &D_7FFFFFFE);
        M2C_FIELD(arg0, s32 *, 4) = -1;
        M2C_FIELD(arg0, s32 *, 8) = -1;
        M2C_FIELD(arg0, s32 *, 0xC) = 0;
        M2C_FIELD(arg0, s32 *, 0) = 0;
    }
}

#ifdef __cplusplus
}
#endif
