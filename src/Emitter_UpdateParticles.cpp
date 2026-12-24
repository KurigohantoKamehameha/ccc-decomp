struct Emitter;
extern "C" {
void Particle_Update(int param_1, int param_2);
int ParticleList_First(unsigned short *param_1);
int ParticleList_Next(unsigned short *param_1);
void ParticleList_RemoveCurrent(short *param_1);

void Emitter_UpdateParticles(Emitter *emitter)
{
    int iVar1;
    int iVar2;

    iVar2 = ((int)emitter) + 0xe0;
    iVar1 = ParticleList_First((unsigned short *)iVar2);
    if (iVar1 != 0) {
        do {
            Particle_Update(iVar1, (int)emitter);
            if ((*(char *)(iVar1 + 0x23c) & 2) != 0) {
                ParticleList_RemoveCurrent((short *)iVar2);
            }
            iVar1 = ParticleList_Next((unsigned short *)iVar2);
        } while (iVar1 != 0);
    }
    return;
}
}
