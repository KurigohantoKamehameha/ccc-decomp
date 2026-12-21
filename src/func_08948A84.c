struct Mtx4 {
    float m[3][4];
    float t[4];
} __attribute__((aligned(16)));
struct Sub {
    char pad00[0xD4];
    signed char fD4;
    signed char fD5;
};
struct Ctx {
    char pad00[0x40];
    unsigned char col[3];
    unsigned char f43;
    float f44;
};
struct Obj {
    char pad00[0x23E];
    short f23E;
};
struct Pos {
    float x, y, z;
};
struct Ctx *func_0894D86C(short);
void func_08998788(struct Pos *, float, float, float);
void Vfpu_Mat4Identity(struct Mtx4 *);
struct Mtx4 *func_089407B4(struct Mtx4 *);
void Vfpu_Mat4Mul(struct Mtx4 *, struct Mtx4 *, struct Mtx4 *);
void func_08941748(struct Sub *, unsigned char *, float);
int func_08943E0C(float, float, float, float);
void func_0894893C(struct Obj *, unsigned char *, float, float, float);
int func_08948A84(struct Obj *a0, struct Sub *a1, struct Mtx4 *a2, float *a3) {
    struct Ctx *ctx = func_0894D86C(a0->f23E);
    struct Mtx4 tmp;
    struct Mtx4 m;
    struct Pos p;
    { float x = a2->t[0]; float y = a2->t[1]; float z = a2->t[2]; func_08998788(&p, x, y, z); }
    Vfpu_Mat4Identity(&m);
    m.t[0] = a2->t[0];
    m.t[1] = a2->t[1];
    m.t[2] = a2->t[2];
    Vfpu_Mat4Mul(&m, func_089407B4(&tmp), &m);
    if ((a1->fD4 & 0x40) || (a1->fD4 & 0x80)) {
        func_08941748(a1, &ctx->f43, a2->t[2]);
        if (ctx->f43 == 0) {
            return 0;
        }
    }
    if (func_08943E0C(m.t[0], m.t[1], m.t[2], ctx->f44)) {
        return 0;
    }
    if (a1->fD5 & 1) { float x = p.x; float y = p.y; float z = p.z; func_0894893C(a0, ctx->col, x, y, z); }
    if (a3) {
        *a3 = a2->t[2];
    }
    return 1;
}
