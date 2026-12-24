extern "C" {

typedef int s32;
typedef short s16;
typedef signed char s8;
typedef s32 M2C_UNK;
extern M2C_UNK g_EffectTrackPool;

s32 EffectTrackPool_Get(s32 arg0)
{
    s32 var_v0;
    int new_var;
    new_var = ((s16)arg0) * 0x4C;
    var_v0 = 0;
    if ((((s16)arg0) >= 0) && (((s16)arg0) < (*((s32 *)(((s8 *)(&g_EffectTrackPool)) + 4))))) {
        var_v0 = (*((s32 *)(((s8 *)(&g_EffectTrackPool)) + 0))) + new_var;
    }
    return var_v0;
}
}
