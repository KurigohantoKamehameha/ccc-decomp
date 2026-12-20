extern "C" {

typedef struct __attribute__((aligned(16))) {
    float x, y, z;
} Vec3;
typedef struct {
    int f00;
    char pad04[0x1DC];
} Part;
typedef struct {
    char pad00[0x84];
    int f84;
    Part *f88;
} Mob;
typedef struct {
    int f00;
    Mob *f04;
} Holder;
typedef struct {
    char pad00[0x48];
    Holder *f48;
    int f4C;
    char f50[0x60];
    int fB0;
    int fB4;
    int fB8;
    int fBC;
} Obj;
extern const char *D_08A29554[1];
extern char D_089BCD20[1];
extern int Mob_FindPart(Mob *, const char *);
extern void func_088E4DD8(Mob *, int, Vec3 *);
extern void Choice_PositionCursor(Obj *);
extern void func_0890F1EC(Obj *, int);
extern void MenuIndicator_Init(void *);
extern void func_088B8848(void *, int);
extern void func_088B81F8(void *, int);
void func_088CCD5C(Obj *s0, int s1) {
    for (int zi = 0; zi < s0->fBC; zi++) {
        int idx = Mob_FindPart(s0->f48->f04, D_08A29554[zi]);
        if (idx >= 0) {
            s0->f48->f04->f88[idx].f00 = s0->f48->f04->f88[idx].f00 & ~4;
        }
    }
    for (int zi = s0->fBC; zi < 6; zi++) {
        int idx = Mob_FindPart(s0->f48->f04, D_08A29554[zi]);
        if (idx >= 0) {
            s0->f48->f04->f88[idx].f00 |= 4;
        }
    }
    int root = Mob_FindPart(s0->f48->f04, D_089BCD20);
    for (int zi = 0; zi < s0->f48->f04->f84; zi++) {
        if (root == zi) {
            continue;
        }
        Vec3 v;
        v.x = 0.0f;
        Vec3 *pk_v = &v;
        v.y = (float)(s0->fBC * -21 / 2);
        v.z = 0.0f;
        func_088E4DD8(s0->f48->f04, zi, &v);
    }
    s0->fB8 = s1;
    Choice_PositionCursor(s0);
    s0->fB0 = 0;
    s0->fB4 &= ~1;
    func_0890F1EC(s0, 1);
    MenuIndicator_Init(s0->f50);
    func_088B8848(s0->f50, 0xC);
    func_088B81F8(s0->f50, 0);
}

}
