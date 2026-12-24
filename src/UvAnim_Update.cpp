extern "C" {
struct O {
    int a;
    char b0 : 2;
    char active : 1;
    char p[3];
    float u;
    float v;
};

extern float g_ParticleStep;
char *KeyAnim_Advance(struct O *, int, int, float);
float KeyAnim_GetRatio(struct O *, int, int);
void Vfpu_Vec2Lerp(float *, void *, void *, float);

void UvAnim_Update(void *o, int k)
{
    char *e = KeyAnim_Advance((O *)o, k, 0x10, g_ParticleStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio((O *)o, k, 0x10);
    if (f == 0.0f)
        return;
    Vfpu_Vec2Lerp(&((O *)o)->u, e + 8, e + 0x18, f);
    ((O *)o)->active = ((O *)o)->u != 0.0f || ((O *)o)->v != 0.0f;
}
}
