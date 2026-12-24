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

#ifdef __cplusplus
extern "C" {
#endif
s32 FixedPool_New(M2C_UNK, M2C_UNK);
s32 FixedPool_Take(s32);
M2C_UNK DList_Init(s32);
extern s32 g_FieldObjLists;
extern s32 g_FieldObjPool;

s32 FieldObj_InitLists(void)
{
    s32 *var_s0;
    s32 temp_v0;
    s32 var_s1;

    g_FieldObjPool = FixedPool_New(0x420, 0x80);
    var_s1 = 0;
    var_s0 = &g_FieldObjLists;
    do {
        temp_v0 = FixedPool_Take(g_FieldObjPool);
        *var_s0 = temp_v0;
        DList_Init(temp_v0 + 0x230);
        var_s1 += 1;
        var_s0 = (s32 *)((s8 *)var_s0 + 4);
    } while (var_s1 < 4);
    return 1;
}

#ifdef __cplusplus
}
#endif
