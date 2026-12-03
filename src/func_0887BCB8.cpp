typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK IfModel_LoadAssets(void *);
M2C_UNK func_0887BCB0(void *);
M2C_UNK func_088E48E4(s32, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_088E6D64(void *);
s32 Pak_PendingCount(s32);

void func_0887BCB8(void *arg0) {
    s32 temp_a0;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0x50);
    switch (temp_a0) {
    case 0:
        if (Pak_PendingCount(temp_a0) == 0) {
            IfModel_LoadAssets(arg0);
            M2C_FIELD(arg0, s32 *, 0x50) = 0xA;
        case 10:
            func_088E6D64(M2C_FIELD(arg0, void **, 0x48));
            func_088E48E4(M2C_FIELD(M2C_FIELD(arg0, void **, 0x48), s32 *, 4), 0, 0, 0);
            func_0887BCB0(arg0);
        }
        return;
    }
}

#ifdef __cplusplus
}
#endif
