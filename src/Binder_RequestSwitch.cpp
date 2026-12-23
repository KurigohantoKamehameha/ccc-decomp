extern "C" {

typedef struct G0B {
    char pad0[0x14];
    int f14;
    int f18;
    int f1C;
    unsigned char b20;
} G0B;
G0B *Binder_Get(void);
void Binder_WaitSwitch(void);
void Binder_RequestSwitch(unsigned char flag) {
    G0B *g = Binder_Get();
    if (flag) {
        if (g->f14 != 2) {
            g->f18 = 2;
            g->f14 = 0;
            g->f1C = g->b20 ? 2 : 1;
        }
    } else {
        if (g->f14 != 1) {
            g->f18 = 1;
            g->f14 = 0;
            g->f1C = g->b20 ? 2 : 1;
        }
    }
    Binder_WaitSwitch();
}

}
