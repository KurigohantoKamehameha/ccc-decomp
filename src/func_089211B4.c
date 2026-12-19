struct Vec3 {
    float x, y, z;
};
struct Vec4 {
    float x, y, z;
    int w;
};
struct Mtx4 {
    int m[16];
};
struct Global211 {
    char pad0[0x1C];
    int f1C;
    struct Vec4 f20;
    struct Vec4 f30;
    struct Mtx4 f40;
    int f80;
    int f84;
    int f88;
};
struct Obj211 {
    char pad0[0xC];
    float f0C;
    char pad10[0x80];
    short f90;
    char pad92[0x76];
    struct Vec3 f108;
    struct Vec3 f114;
    char pad120[0x44];
    int f164;
};
extern struct Global211 D_08B5D290;
void func_08954C50(struct Obj211 *, struct Mtx4 *);
void func_089211B4(struct Obj211 *a0) {
    struct Vec4 z;
    struct Mtx4 m;
    if (D_08B5D290.f1C & 1) {
        a0->f108 = *(struct Vec3 *)&D_08B5D290.f20; a0->f114 = *(struct Vec3 *)&D_08B5D290.f30;
        D_08B5D290.f20 = z;
        D_08B5D290.f30 = z;
        D_08B5D290.f1C &= ~1;
    } else if (D_08B5D290.f1C & 2) {
        func_08954C50(a0, &D_08B5D290.f40);
        D_08B5D290.f40 = m;
        D_08B5D290.f1C &= ~2;
    }
    if (D_08B5D290.f1C & 8) {
        a0->f164 = D_08B5D290.f84;
        D_08B5D290.f84 = -1;
        D_08B5D290.f1C &= ~8;
    }
    if (D_08B5D290.f1C & 0x20) {
        a0->f0C = (float)D_08B5D290.f88;
        D_08B5D290.f88 = 0;
        D_08B5D290.f1C &= ~0x20;
    }
    if (D_08B5D290.f1C & 4) {
        if (D_08B5D290.f80 & 1) {
            a0->f90 |= 0x4000;
        }
        D_08B5D290.f80 = 0;
        D_08B5D290.f1C &= ~4;
    }
}
