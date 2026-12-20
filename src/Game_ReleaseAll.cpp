typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK ParamTables_Free();
M2C_UNK func_08833198();
M2C_UNK func_08873BF0();
M2C_UNK MainMenu_Unload();
M2C_UNK func_088942AC();
M2C_UNK func_088E1624();
M2C_UNK File_Free(s32);
M2C_UNK func_0895CBDC();
M2C_UNK func_08966060();
extern s32 D_08B64370;

void Game_ReleaseAll(void) {
    func_088E1624();
    func_08873BF0();
    func_088942AC();
    MainMenu_Unload();
    File_Free(D_08B64370);
    ParamTables_Free();
    func_08833198();
    func_08966060();
    func_0895CBDC();
}

#ifdef __cplusplus
}
#endif
