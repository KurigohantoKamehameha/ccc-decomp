extern "C" {

typedef int s32;
typedef signed char s8;

s32 BgField_PartsEnd(void *arg0)
{
    s32 temp_v0;
    if (arg0) {
        temp_v0 = *((s32 *)(((s8 *)arg0) + 0x154));
    } else {
        temp_v0 = *((s32 *)(((s8 *)arg0) + 0x154));
    }
    if ((((s32)(temp_v0 - (*((s32 *)(((s8 *)arg0) + 0x150))))) / 48) == 0) {
        return 0;
    }
    return temp_v0;
}
}
