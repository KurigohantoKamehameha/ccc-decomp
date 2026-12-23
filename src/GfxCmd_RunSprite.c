typedef struct {
    unsigned short u;
    unsigned short v;
    float x;
    float y;
    float z;
} Vtx;
typedef struct {
    int f00;
    int f04;
    int f08;
    int f0C;
    int f10;
} Tex;
typedef struct {
    int f00;
    int f04;
    float f08;
    float f0C;
    float f10;
    float f14;
    float f18;
    int f1C;
    int f20;
    int f24;
    int f28;
} Sprite;
extern void *sceGuGetMemory(int);
extern Tex *Gfx_UseTexture(int);
extern void Gfx_BindTexture(Tex *, int, int);
extern void Gfx_RotatePoint(float *, float *, float);
extern void func_08996FA8(int);
extern void sceGuDrawArray(int, int, int, void *, void *);
int GfxCmd_RunSprite(Sprite *s) {
    Vtx *v = (Vtx *)sceGuGetMemory(0x40);
    Tex *tex = Gfx_UseTexture(s->f20);
    float w, h;
    if (!tex) {
        return 1;
    }
    Gfx_BindTexture(tex, s->f24, s->f20);
    w = (float)tex->f0C * s->f10;
    h = (float)tex->f10 * s->f14;
    v[0].x = -w;
    v[0].y = -h;
    v[0].z = 0.0f;
    v[1].x = w;
    v[1].y = -h;
    v[1].z = 0.0f;
    v[2].x = -w;
    v[2].y = h;
    v[2].z = 0.0f;
    v[3].x = w;
    v[3].y = h;
    v[3].z = 0.0f;
    if (s->f18 != 0.0f) {
        Gfx_RotatePoint(&v[0].x, &v[0].y, s->f18);
        Gfx_RotatePoint(&v[1].x, &v[1].y, s->f18);
        Gfx_RotatePoint(&v[2].x, &v[2].y, s->f18);
        Gfx_RotatePoint(&v[3].x, &v[3].y, s->f18);
    }
    v[0].x += s->f08;
    v[0].y += s->f0C;
    v[1].x += s->f08;
    v[1].y += s->f0C;
    v[2].x += s->f08;
    v[2].y += s->f0C;
    v[3].x += s->f08;
    v[3].y += s->f0C;
    v[0].u = 0;
    v[0].v = 0;
    v[1].u = tex->f04;
    v[1].v = 0;
    v[2].u = 0;
    v[2].v = tex->f08;
    v[3].u = tex->f04;
    v[3].v = tex->f08;
    switch (s->f1C) {
    case 1: {
        float u0 = v[0].u;
        float v0 = v[0].v;
        float u2;
        float v2;
        v[0].u = v[1].u;
        v[0].v = v[1].v;
        v[1].u = u0;
        v[1].v = v0;
        u2 = v[2].u;
        v2 = v[2].v;
        v[2].u = v[3].u;
        v[2].v = v[3].v;
        v[3].u = u2;
        v[3].v = v2;
        break;
    }
    case 2: {
        float u0 = v[0].u;
        float v0 = v[0].v;
        float u1;
        float v1;
        v[0].u = v[2].u;
        v[0].v = v[2].v;
        v[2].u = u0;
        v[2].v = v0;
        u1 = v[1].u;
        v1 = v[1].v;
        v[1].u = v[3].u;
        v[1].v = v[3].v;
        v[3].u = u1;
        v[3].v = v1;
        break;
    }
    case 3: {
        float u0 = v[0].u;
        float v0 = v[0].v;
        float u1;
        float v1;
        v[0].u = v[3].u;
        v[0].v = v[3].v;
        v[3].u = u0;
        v[3].v = v0;
        u1 = v[1].u;
        v1 = v[1].v;
        v[1].u = v[2].u;
        v[1].v = v[2].v;
        v[2].u = u1;
        v[2].v = v1;
        break;
    }
    }
    func_08996FA8(s->f28);
    sceGuDrawArray(4, 0x800182, 4, 0, v);
    return 1;
}
