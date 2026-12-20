typedef struct {
    char pad00[0x24];
    int f24;
    int f28;
    char pad2C[0xC];
    int f38;
    int f3C;
} Save;
typedef struct {
    int f00;
    char pad04[0x1BC];
    void *f1C0;
} Obj;
extern Save g_Save;
extern char D_089BD724[1];
extern char D_089BD738[1];
extern char D_089BD74C[1];
extern char D_089BD760[1];
int sprintf(char *, const char *, ...);
int func_088D7638(void *, int);
void Event_RequestPak(void *, const char *, int, unsigned char, unsigned char);
void func_088DAF9C(Obj *a0, int a1, unsigned char a2, int a3, unsigned char a4) {
    char buf[0x80];
    int s4 = -1;
    int s5 = a3;
    int k;
    int base;
    if (a3 == -1) {
        if (g_Save.f24 == 0x26) {
            s5 = g_Save.f3C;
        } else {
            s5 = g_Save.f28;
        }
    }
    k = a1;
    base = s5;
    if (k >= 6 && k < 9) {
        int ch = g_Save.f38;
        if (ch == 0x11) {
            sprintf(buf, D_089BD724, a1, base);
            if (a1 == 6) {
                s4 = s5 + 0x19;
            } else if (a1 == 7) {
                s4 = s5 + 0x1E;
            } else if (a1 == 8) {
                s4 = s5 + 0x23;
            }
        } else if (ch == 0x12) {
            sprintf(buf, D_089BD738, a1, base);
            if (a1 == 6) {
                s4 = s5 + 0x28;
            } else if (a1 == 7) {
                s4 = s5 + 0x2D;
            } else if (a1 == 8) {
                s4 = s5 + 0x32;
            }
        } else if (ch == 0x13) {
            sprintf(buf, D_089BD74C, a1, base);
            if (a1 == 6) {
                s4 = s5 + 0x37;
            } else if (a1 == 7) {
                s4 = s5 + 0x3C;
            } else if (a1 == 8) {
                s4 = s5 + 0x41;
            }
        } else {
            sprintf(buf, D_089BD760, a1, base);
            if (a1 == 6) {
                s4 = s5 + 0x46;
            } else if (a1 == 7) {
                s4 = s5 + 0x4B;
            } else if (a1 == 8) {
                s4 = s5 + 0x50;
            }
        }
        if (func_088D7638(a0->f1C0, s4) == 0) {
            Event_RequestPak(a0->f1C0, buf, s4, a2, a4);
            a0->f00 = 1;
        }
    }
}
