struct Sub { char pad[0xEC]; char fEC; };
struct Obj {
    int f00;
    char pad04[8];
    float f0C;
    char pad10[0x80];
    short f90;
    short f92[32];
    unsigned char fD2;
    char padD3[5];
    struct Sub *fD8;
    int (*cb)(struct Obj *, void *);
    int fE0;
    void *fE4;
    char padE8[0xE];
    unsigned short fF6;
    char padF8[0xC];
    float f104;
};
struct Ch { int f00; short f04; };
void func_08953F24(struct Obj *);
void func_089541DC(struct Obj *);
void func_08943BC8(void);
void func_08943B78(struct Obj *);
struct Ch *func_089556BC(short);
int func_0895511C(struct Ch *, unsigned int, int, float);
void func_08954560(struct Obj *);
void func_08954C00(struct Obj *);
void func_08954798(struct Obj *o, float dt) {
    if (o->cb && !(o->fF6 & 1)) {
        if (!o->cb(o, o->fE4)) return;
    }
    if (o->fD2 && !(o->f90 & 0x2000)) {
        int active = 0;
        int i;
        dt = o->f104 * dt;
        func_08953F24(o);
        func_089541DC(o);
        if (o->fD8) {
            o->fD8->fEC = 0;
        }
        func_08943BC8();
        func_08943B78(o);
        for (i = 0; i < 0x20; i++) {
            struct Ch *c = func_089556BC(o->f92[i]);
            if (c) {
                if (o->f90 & 0x200) {
                    c->f04 |= 4;
                }
                if (func_0895511C(c, (unsigned int)o->f0C, o->f00, dt)) {
                    active++;
                }
            }
        }
        if (!active) {
            if (o->f90 & 0x100) {
                func_08954C00(o);
                return;
            }
            func_08954560(o);
        }
        o->f0C += dt;
    }
    if (o->cb && (o->fF6 & 1)) {
        o->cb(o, o->fE4);
    }
}
