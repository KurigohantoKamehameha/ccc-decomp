extern "C" {
struct O {
    int a;
    char b0 : 2;
    char active : 1;
    char p[3];
    float x;
    float y;
    float z;
};

extern float g_ParticleStep;
char *KeyAnim_Advance(struct O *, int, int, float);
float KeyAnim_GetRatio(struct O *, int, int);
void OffsetAnim_Interpolate(struct O *, float *, int, int, void *, float);

void OffsetAnim_Update(struct O *o, int k)
{
    char *e = KeyAnim_Advance(o, k, 0x14, g_ParticleStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio(o, k, 0x14);
    if (f == 0.0f)
        return;
    OffsetAnim_Interpolate(o, &o->x, k, 0x14, e, f);
    o->active = o->x != 0.0f || o->y != 0.0f || o->z != 0.0f;
}
}
