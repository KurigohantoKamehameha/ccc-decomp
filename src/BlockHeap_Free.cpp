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

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK memset(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 D_08A29A00;

void BlockHeap_Free(void *arg0, void *arg1)
{
    void *temp_a0;
    void *temp_a1;
    void *var_a0;
    void *var_s1;

    var_s1 = (arg1 - M2C_FIELD(arg1, s8 *, -4)) - 0x58;
    M2C_FIELD(var_s1, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, s32 *, 8) = (s32)(M2C_FIELD(arg0, s32 *, 8) + M2C_FIELD(var_s1, s32 *, 0x10));
    if (D_08A29A00 == 1) {
        memset(arg1, 0xCD, M2C_FIELD(var_s1, s32 *, 0x10) - (arg1 - var_s1));
    }
    temp_a1 = M2C_FIELD(var_s1, void **, 0x50);
    var_a0 = M2C_FIELD(var_s1, void **, 0x4C);
    if (!(M2C_FIELD(temp_a1, u8 *, 0x15) & 1)) {
        M2C_FIELD(var_a0, void **, 0x50) = temp_a1;
        M2C_FIELD(temp_a1, void **, 0x4C) = (void *)M2C_FIELD(var_s1, void **, 0x4C);
        temp_a0 = M2C_FIELD(var_s1, void **, 0x50);
        M2C_FIELD(temp_a0, s32 *, 0x10) = (s32)(M2C_FIELD(temp_a0, s32 *, 0x10) + M2C_FIELD(var_s1, s32 *, 0x10));
        var_s1 = M2C_FIELD(var_s1, void **, 0x50);
        var_a0 = M2C_FIELD(var_s1, void **, 0x4C);
    }
    if (!(M2C_FIELD(var_a0, u8 *, 0x15) & 1)) {
        M2C_FIELD(M2C_FIELD(var_a0, void **, 0x4C), void **, 0x50) = var_s1;
        M2C_FIELD(var_s1, s32 *, 0x10) =
            (s32)(M2C_FIELD(var_s1, s32 *, 0x10) + M2C_FIELD(M2C_FIELD(var_s1, void **, 0x4C), s32 *, 0x10));
        M2C_FIELD(var_s1, void **, 0x4C) = (void *)M2C_FIELD(M2C_FIELD(var_s1, void **, 0x4C), void **, 0x4C);
    }
    if (!(M2C_FIELD(var_s1, u8 *, 0x15) & 2)) {
        M2C_FIELD(arg0, s32 *, 0x60) = (s32)M2C_FIELD(var_s1, s32 *, 0x50);
    }
    M2C_FIELD(var_s1, u8 *, 0x15) = 0U;
}

#ifdef __cplusplus
}
#endif
