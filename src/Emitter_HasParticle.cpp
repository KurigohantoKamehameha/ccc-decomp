#define NULL 0
typedef int s32;
typedef unsigned int u32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
typedef double f64;
typedef long long s64;
typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void *ParticleList_First(s32);
void *ParticleList_Next(s32);

s32 Emitter_HasParticle(s32 arg0, s16 arg1)
{
    s32 temp_s0;
    void *var_a0;

    if (arg1 >= 0) {
        temp_s0 = arg0 + 0xE0;
        var_a0 = ParticleList_First(temp_s0);
        if (var_a0 != NULL) {
        loop_2:
            if (arg1 != M2C_FIELD(var_a0, s16 *, 0x23E)) {
                var_a0 = ParticleList_Next(temp_s0);
                if (var_a0 == NULL) {
                    return 0;
                }
                goto loop_2;
            }
            return 1;
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
