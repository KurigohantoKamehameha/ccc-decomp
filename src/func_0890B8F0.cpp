extern "C" {

typedef struct G0B {
    char pad0[0x14];
    int f14;
    int f18;
    int f1C;
    unsigned char b20;
} G0B;
G0B *func_0890B188(void);
void func_0890B31C(void);
void func_0890B8F0(unsigned char flag) {
    G0B *g = func_0890B188();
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
    func_0890B31C();
}

}
