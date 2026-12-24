extern "C" {

typedef int s32;
typedef signed char s8;

s32 BgField_AnimPartsEnd(void *arg0)
{
    s32 new_var2[2];
    new_var2[1] = *((s32 *)(((s8 *)arg0) + 0x160));
    if ((((s32)(new_var2[1] - (*((s32 *)(((s8 *)arg0) + 0x15C))))) / 608) == 0) {
        new_var2[0] = 0;
        return new_var2[0];
    }
    return new_var2[1];
}
}
