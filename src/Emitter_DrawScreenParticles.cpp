#ifdef __cplusplus
extern "C" {
#endif
int Particle_DrawScreen(int, int, int);
int ParticleList_First(int);
int ParticleList_Next(int);

void Emitter_DrawScreenParticles(int arg0, int arg1)
{
    int temp_s2;
    int var_a0;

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
