extern "C" {

typedef int s32;
typedef short s16;
typedef signed char s8;
typedef s32 M2C_UNK;
extern M2C_UNK g_ParticlePool;

s32 ParticlePool_Get(s32 arg0)
{
    s32 new_var;
    if ((((s16)arg0) >= 0) && (((s16)arg0) < (*((s32 *)(((s8 *)(&g_ParticlePool)) + 4))))) {
        new_var = *((s32 *)(((s8 *)(&g_ParticlePool)) + 0));
        return new_var + (((s16)arg0) * 0x250);
    }
    return 0;
}
}
