struct SpeedKeyAnim;
extern "C" {
struct K {
    char pad[3];
    char flags;
    int pad4;
    float a;
    char pad0C[8];
    float b;
};

struct E {
    int pad[2];
    float v;
};

void KeyAnim_GetSplineKeys(void *, void *, unsigned char, E **, E **, E **, E **);
float Math_CatmullRom(float, float, float, float, float);

void SpeedAnim_Interpolate(SpeedKeyAnim *speedKeyAnim, float *o, void *q, unsigned char m, void *c, float f)
{
    int k = ((K *)c)->flags & 0x10;
    if (k == 0) {
        float a = ((K *)c)->a;
        *o = (((K *)c)->b - a) * f + a;
    } else if (k == 0x10) {
        E *e0, *e1, *e2, *e3;
        KeyAnim_GetSplineKeys((void *)speedKeyAnim, q, m, &e0, &e1, &e2, &e3);
        *o = Math_CatmullRom(e0->v, e1->v, e2->v, e3->v, f);
    }
}
}
