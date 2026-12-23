struct E { unsigned int flags; char pad[0xC]; char m[0x80]; int f90; char pad2[0x11C - 0x94]; float f11C; char pad3[0xC]; float f12C; char pad4[0x1D0 - 0x130]; unsigned char f1D0; char pad5[0x6C0 - 0x1D1]; };
struct M { int a; int b; E *e; };
extern "C" float Motion_GetLength(int);
extern "C" void func_088FBCA8(void *);
#define MIN(a, b) ((a) <= (b) ? (a) : (b))
extern "C" void BgField_PlayModel(M *m, int i, bool on)
{
    E *e = &m->e[i];
    if (e == 0 || !(e->flags & 1)) return;
    if (e->f90 != 0) {
        e->f11C = MIN(Motion_GetLength(e->f90), 0.0f);
        if (on) { e->f12C = 0.0f; } else { float one = 1.0f; e->f12C = one; }
        func_088FBCA8(e->m);
    }
    e->f1D0 = on & 0xFF;
}
