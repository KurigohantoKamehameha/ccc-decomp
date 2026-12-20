typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK DungeonDamage_Ctor(s32);
M2C_UNK func_088C0590(s32);
s32 Mem_New(M2C_UNK);
M2C_UNK LayoutRes_Load(M2C_UNK *, M2C_UNK, M2C_UNK);
s32 LayoutRes_Get(M2C_UNK, M2C_UNK);
M2C_UNK func_088E4AE0(s32, M2C_UNK);
M2C_UNK func_088E4ED8(s32, M2C_UNK, M2C_UNK, M2C_UNK);
extern M2C_UNK D_089BBC60;
extern s32 D_08A29400;

void DungeonDamage_Open(void) {
    s32 temp_v0;
    s32 var_s1;

    LayoutRes_Load(&D_089BBC60, 0x3F, 5);
    func_088E4AE0(LayoutRes_Get(0x3F, 1), 0x19);
    var_s1 = 0;
    temp_v0 = Mem_New(0x140);
    if (temp_v0 != 0) {
        DungeonDamage_Ctor(temp_v0);
        var_s1 = temp_v0;
    }
    D_08A29400 = var_s1;
    func_088C0590(var_s1);
    func_088E4ED8(LayoutRes_Get(0x3F, 1), 0, 0, -1);
    func_088E4ED8(LayoutRes_Get(0x3F, 1), 1, 0, -1);
    func_088E4ED8(LayoutRes_Get(0x3F, 1), 2, 0, -1);
    func_088E4ED8(LayoutRes_Get(0x3F, 1), 3, 0, -1);
}

#ifdef __cplusplus
}
#endif
