extern "C" {

typedef struct {
    float x, y;
} Vec2;
typedef struct {
    float x, y, z;
} Vec3;
typedef struct {
    char pad00[0x100];
    Vec3 f100;
    char pad10C[0x54];
    unsigned char f160;
    unsigned char f161;
    unsigned char f162;
    unsigned char f163;
} Obj0;
typedef struct {
    char pad00[0x20];
    void *f20;
    int f24;
    int f28;
    char pad2C[0x20];
    float f4C;
    float f50;
    char pad54[0x38];
    Vec2 f8C;
    char pad94[0xC];
    unsigned short fA0;
} Obj1;
typedef struct {
    int f00;
    int f04;
    int f08;
    int f0C;
    int f10;
    int f14;
    int f18;
    float f1C;
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
} Params;
extern int func_08956180(int);
extern void sceGuBlendFunc(int, int, int, unsigned int, unsigned int);
extern float func_08956118(void *);
extern float func_08956120(void *);
extern void func_0894F140(Params *);
void func_0894A0C8(Obj0 *a, Obj1 *b) {
    if (!b || !a) {
        return;
    }
    int mode = func_08956180(b->f28);
    if (mode == 0) {
        sceGuBlendFunc(0, 2, 3, 0, 0);
    } else if (mode == 1) {
        sceGuBlendFunc(0, 2, 10, 0, 0xFFFFFFFF);
    } else if (mode == 2) {
        sceGuBlendFunc(2, 2, 10, 0, 0xFFFFFFFF);
    } else if (mode == 3) {
        sceGuBlendFunc(0, 2, 1, 0, 0);
    }
    Vec2 v2 = b->f8C;
    Vec2 *pv2 = &v2;
    int x0 = (int)v2.x;
    int x1 = (int)(v2.y + v2.x);
    int c0 = a->f160;
    int c1 = a->f161;
    int c2 = a->f162;
    int c3 = a->f163;
    int id = b->fA0; Vec3 v3 = a->f100;
    Vec3 *pv3 = &v3;
    float px = v3.x;
    float py = v3.y;
    float pz = v3.z;
    float sx = 1.0f;
    float sy = 1.0f;
    void *tex = b->f20;
    if (tex) {
        sx = func_08956118(tex);
        sy = func_08956120(tex);
    }
    float u0 = b->f4C;
    float u1 = b->f50;
    Params p;
    p.f00 = id;
    p.f04 = x0;
    p.f08 = x1;
    p.f0C = c0;
    p.f10 = c1;
    p.f14 = c2;
    p.f18 = c3;
    p.f1C = px;
    p.f20 = py;
    p.f24 = pz;
    p.f28 = sx;
    p.f2C = sy;
    p.f30 = u0;
    p.f34 = u1;
    func_0894F140(&p);
}

}
