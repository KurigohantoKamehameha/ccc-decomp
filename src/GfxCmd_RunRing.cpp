#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    float u;
    float v;
    int color;
    float x;
    float y;
    float z;
} Vtx;
typedef struct {
    int f00;
    int f04;
    float f08;
    float f0C;
    float f10;
    float f14;
    float f18;
    float f1C;
    int f20;
    int f24;
    int f28;
    int f2C;
    int f30;
} Ring;
extern void *Gfx_UseTexture(int);
extern void func_0899699C(int);
extern void *sceGuGetMemory(unsigned int);
extern void Gfx_BindTexture(void *, int, int);
extern float func_08988E4C(float);
extern float func_08988F74(float);
extern void sceGuDrawArray(int, int, int, void *, void *);
extern void sceGuEnable(int);
int GfxCmd_RunRing(Ring *c) {
    int i;
    Vtx *b;
    void *k;
    float angle, add;
    k = Gfx_UseTexture(c->f24);
    if (!k) func_0899699C(9);
    b = (Vtx *)sceGuGetMemory(sizeof(Vtx) * (c->f20 * 4 + 1));
    Gfx_BindTexture(k, c->f28, c->f24);
    angle = 0.0f;
    add = 6.2831855f / (float)c->f20;
    for (i = 0; i < c->f20 * 4; i += 4) {
        b[i + 0].x = func_08988E4C(angle) * c->f1C * c->f10;
        b[i + 0].y = func_08988F74(angle) * c->f1C * c->f14;
        b[i + 0].z = 0.0f;
        b[i + 0].x += c->f08;
        b[i + 0].y += c->f0C;
        b[i + 0].color = c->f30;
        b[i + 1].x = func_08988E4C(add + angle) * c->f1C * c->f10;
        b[i + 1].y = func_08988F74(add + angle) * c->f1C * c->f14;
        b[i + 1].z = 0.0f;
        b[i + 1].x += c->f08;
        b[i + 1].y += c->f0C;
        b[i + 1].color = c->f30;
        b[i + 2].x = func_08988E4C(angle) * c->f18 * c->f10;
        b[i + 2].y = func_08988F74(angle) * c->f18 * c->f14;
        b[i + 2].z = 0.0f;
        b[i + 2].x += c->f08;
        b[i + 2].y += c->f0C;
        b[i + 2].color = c->f2C;
        b[i + 3].x = func_08988E4C(add + angle) * c->f18 * c->f10;
        b[i + 3].y = func_08988F74(add + angle) * c->f18 * c->f14;
        b[i + 3].z = 0.0f;
        b[i + 3].x += c->f08;
        b[i + 3].y += c->f0C;
        b[i + 3].color = c->f2C;
        angle += add;
        sceGuDrawArray(4, 0x80019F, 4, 0, &b[i]);
    }
    if (!k) sceGuEnable(9);
    return 1;
}
#ifdef __cplusplus
}
#endif
