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

void OffsetAnim_Update(void *o, int k)
{
    char *e = KeyAnim_Advance((O *)o, k, 0x14, g_ParticleStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio((O *)o, k, 0x14);
    if (f == 0.0f)
        return;
    OffsetAnim_Interpolate((O *)o, &((O *)o)->x, k, 0x14, e, f);
    ((O *)o)->active = ((O *)o)->x != 0.0f || ((O *)o)->y != 0.0f || ((O *)o)->z != 0.0f;
}
}
