struct Task {
    char pad0[0xDC];
    void *fDC;
    int fE0;
    void *fE4;
    int fE8;
    int fEC;
    int fF0;
    unsigned short fF4;
    unsigned short fF6;
};
struct Sub {
    int f00;
    int f04;
    float f08;
};
extern unsigned short D_08A1FA48;
void func_0883BEE4(void);
void func_0895B1CC(void);
void func_0895B354(void);
void func_0895B3C4(void);
void func_0895B434(void);
void func_0895B4A4(void);
void func_0895B514(void);
struct Task *func_08956708(int, int, void (*)(void));
struct Sub *func_0895A1D8(struct Task *);
struct Task *func_0895A36C(int p0, int p1, int p2, int p3, float f0) {
    struct Task *t;
    struct Sub *sub;
    if (p1 == -1) {
        return 0;
    }
    t = func_08956708(p1, 1, func_0895B1CC);
    sub = 0;
    if (t) {
        if (f0 >= 0.0f) {
            sub = func_0895A1D8(t);
            sub->f08 = f0;
        }
        t->fEC = p2;
        t->fF0 = p0;
        switch (p3) {
        case 2:
            t->fF6 |= D_08A1FA48;
            t->fDC = (void *)func_0883BEE4;
            t->fE4 = 0;
            break;
        case 3:
            if (sub) { t->fDC = (void *)func_0895B354; t->fE4 = &sub->f08; }
            else { t->fDC = (void *)func_0895B354; t->fE4 = 0; }
            break;
        case 4:
            if (sub) { t->fDC = (void *)func_0895B3C4; t->fE4 = &sub->f08; }
            else { t->fDC = (void *)func_0895B3C4; t->fE4 = 0; }
            break;
        case 5:
            if (sub) { t->fDC = (void *)func_0895B434; t->fE4 = &sub->f08; }
            else { t->fDC = (void *)func_0895B434; t->fE4 = 0; }
            break;
        case 6:
            if (sub) { t->fDC = (void *)func_0895B4A4; t->fE4 = &sub->f08; }
            else { t->fDC = (void *)func_0895B4A4; t->fE4 = 0; }
            break;
        case 7:
            t->fF6 |= D_08A1FA48;
            if (sub) { t->fDC = (void *)func_0895B514; t->fE4 = &sub->f08; }
            else { t->fDC = (void *)func_0895B514; t->fE4 = 0; }
            break;
        }
    }
    return t;
}
