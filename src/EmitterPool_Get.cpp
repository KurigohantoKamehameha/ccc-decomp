extern "C" {

typedef int s32;
typedef short s16;
typedef signed char s8;
typedef s32 M2C_UNK;
extern M2C_UNK g_EmitterPool;

s32 EmitterPool_Get(s32 arg0)
{
    int new_var;
    s32 var_v0;
    var_v0 = 0;
    new_var = ((s16)arg0) * 0xFC;
    if ((((s16)arg0) >= 0) && (((s16)arg0) < (*((s32 *)(((s8 *)(&g_EmitterPool)) + 4))))) {
        var_v0 = (*((s32 *)(((s8 *)(&g_EmitterPool)) + 0))) + new_var;
    }
    if (0) {
    }
    return var_v0;
}
}
