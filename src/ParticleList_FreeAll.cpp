extern "C" {

typedef int s32;
typedef short s16;
typedef signed char s8;
int ParticlePool_Free(int);
int ParticlePool_Get(int);

void ParticleList_FreeAll(void *arg0)
{
    s16 var_s1;
    s32 new_var;
    s16 var_s2;
    var_s1 = *((s16 *)(((s8 *)arg0) + 6));
    if (var_s1 >= 0) {
        var_s2 = var_s1;
        do {
            new_var = (s32)var_s2;
            var_s1 = *((s16 *)(((s8 *)ParticlePool_Get((s32)var_s1)) + 0x240));
            ParticlePool_Free(new_var);
            var_s2 = var_s1;
        } while (var_s1 >= 0);
    }
    *((s16 *)(((s8 *)arg0) + 6)) = -1;
    *((s16 *)(((s8 *)arg0) + 8)) = -1;
    *((s16 *)(((s8 *)arg0) + 0xA)) = 0;
}
}
