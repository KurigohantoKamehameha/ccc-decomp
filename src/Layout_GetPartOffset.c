struct Entry88 {
    int f00;
    char pad04[0x20];
    int f24;
    char pad28[0x1B8];
};
struct Entry50 {
    int f00;
    float f04;
    float f08;
    float f0C;
    float f10;
    float f14;
    float f18;
    float f1C;
    char pad20[0x10];
    int f30;
};
struct Obj3D1 {
    char pad0[0x50];
    struct Entry50 *f50;
    char pad54[0x34];
    struct Entry88 *f88;
};
struct Sub3D1 {
    int f00;
    char pad04[0x10];
    int f14;
    int f18;
    float *f1C;
    char pad20[0x24];
    float f44;
    char pad48[0x1C];
    float f64;
    char pad68[0x3C];
    unsigned int fA4;
    char padA8[0x18];
    unsigned int fC0;
    char padC4[0x34];
    unsigned int fF8;
    char padFC[0x18];
    unsigned int f114;
    char pad118[0x18];
    unsigned int f130;
};
int Layout_GetPartOffset(struct Obj3D1 *a0, int a1, struct Sub3D1 *a2, float *a3, float *t0, float *t1) {
    float *t2 = a2->f1C;
    struct Entry50 *f50 = a0->f50;
    int flag = 0;
    if (a2->f14 != -1) {
        a3[1] += (float)a0->f88[a2->f14].f24;
        flag = a0->f88[a2->f14].f00 & 0x100;
    }
    if (f50) {
        struct Entry50 *p = &f50[a1];
        if (((p->f30 & 0x10000) | flag) || (a2->f00 & 0x200)) {
            if (p->f14 != 0.0f) {
                t1[0] += p->f14;
                a2->fF8 |= 0x80000000;
            }
            if (p->f18 != 0.0f) {
                t1[1] += p->f18;
                a2->f114 |= 0x80000000;
            }
            if (p->f1C != 0.0f) {
                t1[2] += p->f1C;
                a2->f130 |= 0x80000000;
            }
            a3[0] += p->f04;
            a3[1] += p->f08;
            if (a2->f00 & 0x2000) {
                a3[0] += a2->f44;
                a3[1] += a2->f64;
            }
            t0[0] += p->f0C;
            t0[1] += p->f10;
            a2->fA4 |= 0x80000000;
            a2->fC0 |= 0x80000000;
            p->f30 &= ~0x10000;
            flag = 1;
        }
    } else {
        flag = 1;
    }
    if (*t2 != 0.0f) {
        t1[2] += *t2;
        a2->f130 |= 0x80000000;
    }
    return flag;
}
