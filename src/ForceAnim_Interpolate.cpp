struct ForceKey;
struct ForceKeyAnim;
struct V {
    int pad[2];
    float v[3];
};

struct K {
    char pad[3];
    char flags;
    int pad4;
    V a;
    char padx[0x20 - 8 - sizeof(V)];
    V b;
};

struct E {
    int pad[2];
    V v;
};

extern "C" void Vfpu_Vec3Lerp(void *, void *, void *, float);
extern "C" void KeyAnim_GetSplineKeys(void *, void *, unsigned char, E **, E **, E **, E **);
extern "C" void sceVfpuVector3Hermite(void *, void *, void *, void *, void *, float);

extern "C" void ForceAnim_Interpolate(ForceKeyAnim *forceKeyAnim, void *o, void *q, unsigned char m, ForceKey *forceKey, float f)
{
    int k = ((K *)forceKey)->flags & 0x10;
    if (k == 0) {
        Vfpu_Vec3Lerp(o, &((K *)forceKey)->a, &((K *)forceKey)->b, f);
    } else if (k == 0x10) {
        E *e0, *e1, *e2, *e3;
        KeyAnim_GetSplineKeys((void *)forceKeyAnim, q, m, &e0, &e1, &e2, &e3);
        sceVfpuVector3Hermite(o, &e0->v, &e1->v, &e2->v, &e3->v, f);
    }
}
