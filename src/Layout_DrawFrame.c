struct Entry88 {
    int f00;
    char pad04[0x28];
    int f2C;
    char pad30[0x154];
    int f184;
    char pad188[0x58];
};
struct Obj3CE {
    char pad0[0x60];
    void (**f60)(struct Obj3CE *, struct Entry88 *, int, int);
    char pad64[0x20];
    int f84;
    struct Entry88 *f88;
};
struct Sub1 {
    char pad0[0x1C];
    int *f1C;
};
void Layout_DrawPart(struct Obj3CE *, struct Entry88 *, int, int, float, float);
int Layout_DrawFrame(struct Obj3CE *a0, struct Sub1 *a1, int a2, int a3, float f0, float f1) {
    int i, count;
    void (**cbs)(struct Obj3CE *, struct Entry88 *, int, int);
    int *p;
    if (!a1->f1C) { return 1; } p = a1->f1C;
    {
        int off = p[1] * 3 + 2;
        p += off;
    }
    cbs = a0->f60;
    if (*p == 0) {
        return 1;
    }
    count = 0;
    for (i = 0; i < a0->f84; i++) {
        int *q;
        for (q = p + 1; *q != -1; q++) {
            struct Entry88 *e = &a0->f88[*q];
            if (e->f2C != i) continue;
            if (!(e->f00 & 4)) {
                if (a3) {
                    Layout_DrawPart(a0, e, a2, *q, f0, f1);
                } else {
                    Layout_DrawPart(a0, e, e->f184, *q, f0, f1);
                }
                if (cbs) {
                    if (cbs[*q]) {
                        cbs[*q](a0, e, a2, a3);
                    }
                }
            }
            count++;
            if (a0->f84 == count) {
                i = 0x100;
                break;
            }
        }
    }
    return 2;
}
