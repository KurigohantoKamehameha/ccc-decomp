typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
s32 Equip_GetSlot0();
s32 Equip_GetSlot1();
s32 Equip_IsSame(s32, s32);

s32 Equip_IsEquipped(s32 arg0)
{
    s32 temp_s1;
    s32 temp_s2;

    if ((arg0 != 0) && ((temp_s2 = Equip_GetSlot0(), temp_s1 = Equip_GetSlot1(), (Equip_IsSame(temp_s2, arg0) != 0)) || (Equip_IsSame(temp_s1, arg0) != 0))) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
