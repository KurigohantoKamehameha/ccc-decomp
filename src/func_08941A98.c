struct Sub {
    void *f00;
    void *f04;
    int f08;
    int f0C;
    int f10;
    unsigned char f14;
    char pad15[3];
    int f18;
    int f1C;
    int f20;
    int f24;
    char *f28;
};
struct Node {
    char pad00[0x23D];
    signed char f23D;
};
struct Obj {
    int f00;
    int f04;
    char pad08[0x24];
    int f2C;
    int f30;
    int f34;
    char pad38[0x70];
    int fA8;
    char padAC[0x28];
    signed char fD4;
    signed char fD5;
    char padD6[0xA];
    char fE0[0xA];
    unsigned short fEA;
    char padEC[4];
    unsigned short fF0;
};
struct Res {
    char pad00[0x90];
    short f90;
    char pad92[0x9E];
    char f130[1];
};
struct Sub *func_08948708(void);
int func_089560B4(int);
int func_08956144(int);
int func_089561CC(int);
struct Res *func_08944184(void);
struct Node *func_0894D2C0(char *);
struct Node *func_0894D320(char *);
void func_08949918(struct Node *);
void func_08948944(struct Node *, struct Obj *, int);
static __inline int HasFlag(struct Res *r) { return ((unsigned int)r->f90 & 0x10) >> 4; }
void func_08941A98(struct Obj *a0, void *a1) {
    struct Sub *s;
    struct Node *p;
    if (a0->fEA == 0) {
        return;
    }
    s = func_08948708();
    s->f00 = a0;
    s->f04 = a1;
    s->f08 = a0->fA8;
    s->f0C = func_089560B4(a0->f04);
    if (a0->fA8 == 1) {
        s->f10 = 4;
    } else {
        s->f10 = func_08956144(a0->f2C);
    }
    s->f14 = ((unsigned int)a0->fD5 & 6) >> 1;
    s->f18 = (func_089560B4(a0->f04) == 0x10 || func_089560B4(a0->f04) == 0x11) ? 1 : 0;
    s->f20 = ((unsigned int)a0->fD4 & 0x10) >> 4;
    if (a0->f34) {
        s->f1C = func_089561CC(a0->f34);
    } else {
        s->f1C = 0;
    }
    s->f24 = ((a0->fD4 & 8) || a0->fA8 == 5) ? 1 : 0;
    s->f28 = HasFlag(func_08944184()) ? func_08944184()->f130 : 0;
    a0->fF0 = 0;
    p = func_0894D2C0(a0->fE0);
    while (p) {
        func_08949918(p);
        func_08948944(p, a0, 0);
        if (p->f23D & 8) {
            a0->fF0++;
        }
        p = func_0894D320(a0->fE0);
    }
}
