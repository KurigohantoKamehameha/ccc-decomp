typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK Particle_DrawScreen(s32, s32, M2C_UNK);
s32 ParticleList_First(s32);
s32 ParticleList_Next(s32);

void Emitter_DrawScreenParticles(s32 arg0, M2C_UNK arg1) {
    s32 temp_s2;
    s32 var_a0;

    temp_s2 = arg0 + 0xE0;
    var_a0 = ParticleList_First(temp_s2);
    if (var_a0 != 0) {
        do {
            Particle_DrawScreen(var_a0, arg0, arg1);
            var_a0 = ParticleList_Next(temp_s2);
        } while (var_a0 != 0);
    }
}

#ifdef __cplusplus
}
#endif
