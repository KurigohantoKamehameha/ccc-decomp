typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
s32 PopupDialog_IsOpen(s32);
s32 FieldDialog_Get();

s32 Dialog_StopScript(void) {
    s32 temp_v0;
    s32 var_v0;

    temp_v0 = FieldDialog_Get();
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_v0 = PopupDialog_IsOpen(temp_v0 + 0x50);
    }
    return var_v0;
}

#ifdef __cplusplus
}
#endif
