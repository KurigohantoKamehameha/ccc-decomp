struct __attribute__((aligned(16))) Vec4 {
    float x, y, z, w;
};
struct __attribute__((aligned(16))) Mat4 {
    float m[4][4];
};
struct Sub168 {
    char pad[0x40];
    struct Mat4 mat;
};
struct Obj {
    char pad0[0xEC];
    int fEC;
    char pad1[0x160 - 0xF0];
    int f160;
    int f164;
    struct Sub168 *f168;
    char pad2[0x1B8 - 0x16C];
    int f1B8;
};
struct GlobalD {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    struct Obj *f18;
};
struct GameState {
    int f0;
    int f4;
};
extern struct GameState g_GameState;
extern struct GlobalD D_08B5D290;
int Script_Update(struct Obj *, int);
void *Actor_FindById(void);
int func_0880A0E8(void *, int, struct Mat4 *);
void Vfpu_Mat4Identity(struct Mat4 *);
void Vfpu_Mat4Mul(struct Mat4 *, struct Mat4 *, struct Mat4 *);
int func_088DEF0C(struct Obj *s) {
    int res;
    if ((s->fEC & 0x10) && !(g_GameState.f4 & 0x10)) {
        return 1;
    }
    D_08B5D290.f18 = s;
    D_08B5D290.fC = s->f1B8;
    res = Script_Update(s, 0);
    if (s->f160 >= 0) {
        void *p = Actor_FindById();
        if (p) {
            struct Mat4 mat;
            if (func_0880A0E8(p, s->f164, &mat)) {
                struct Sub168 *sub = s->f168;
                if (sub) {
                    struct Vec4 sc;
                    struct Mat4 m2;
                    struct Vec4 *psc = &sc;
                    sc.x = 10.0f;
                    sc.y = 10.0f;
                    sc.z = 10.0f;
                    sc.w = 10.0f;
                    Vfpu_Mat4Identity(&m2);
                    m2.m[0][0] = sc.x;
                    m2.m[1][1] = sc.y;
                    m2.m[2][2] = sc.z;
                    Vfpu_Mat4Mul(&mat, &mat, &m2);
                    sub->mat = mat;
                }
            }
        }
    }
    return res;
}
