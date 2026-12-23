typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
s32 Event_IsPakReady();
M2C_UNK Field_LoadMapTextures(s32);
s32 BgField_IsCurrentServantName();
s32 BgField_GetId();

s32 Event_LoadMapTextures(void) {
    if (Event_IsPakReady() != 0) {
        if (BgField_IsCurrentServantName() != 0) {
            Field_LoadMapTextures(BgField_GetId());
        }
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
