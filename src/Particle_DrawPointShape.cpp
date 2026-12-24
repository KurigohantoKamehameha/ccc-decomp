extern "C" {
struct U {
    char p[0x30];
    float x, y, z;
};
struct U *ParticlePool_GetMatrixOrNull(int);
void *sceGuGetMemory(int);
void Vfpu_Vec3Set(void *, float, float, float);
void sceGuDrawArray(int, int, int, void *, void *);

void Particle_DrawPointShape(int a, int k, unsigned short id)
{
    struct U *u = ParticlePool_GetMatrixOrNull((short)id);
    switch (k) {
    case 0: {
        void *v = sceGuGetMemory(0xC);
        Vfpu_Vec3Set(v, u->x, u->y, u->z);
        sceGuDrawArray(0, 0x180, 1, 0, v);
    } break;
    case 1: {
        void *v = sceGuGetMemory(0xC);
        Vfpu_Vec3Set(v, u->x, u->y, u->z);
        sceGuDrawArray(0, 0x180, 1, 0, v);
    } break;
    }
}
}
