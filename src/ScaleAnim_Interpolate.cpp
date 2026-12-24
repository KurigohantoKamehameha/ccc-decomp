struct ScaleKeyAnim;
struct Vec3;
struct V {
    int pad[2];
    float v[3];
};

struct K {
    char pad[3];
    char flags;
    int pad4;
    V a;
    char padx[0x1C - 8 - sizeof(V)];
    V b;
};

struct E {
    int pad[2];
    V v;
};

extern "C" void Vfpu_Vec3Lerp(void *, void *, void *, float);
extern "C" void KeyAnim_GetSplineKeys(void *, void *, unsigned char, E **, E **, E **, E **);
extern "C" void sceVfpuVector3Hermite(void *, void *, void *, void *, void *, float);

extern "C" void ScaleAnim_Interpolate(ScaleKeyAnim *scaleKeyAnim, Vec3 *o, void *q, unsigned char m, void *c, float f)
{
    int k = ((K *)c)->flags & 0x10;
    if (k == 0) {
        Vfpu_Vec3Lerp((void *)o, &((K *)c)->a, &((K *)c)->b, f);
    } else if (k == 0x10) {
        E *e0, *e1, *e2, *e3;
        KeyAnim_GetSplineKeys((void *)scaleKeyAnim, q, m, &e0, &e1, &e2, &e3);
        sceVfpuVector3Hermite((void *)o, &e0->v, &e1->v, &e2->v, &e3->v, f);
    }
}
