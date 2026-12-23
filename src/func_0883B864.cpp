extern "C" {
struct Unit { int f0; char pad4[0x1248]; int f124C; int f1250; int f1254; char pad1258[0x12C]; };
struct Side { int cmd[6]; int f18[6]; char pad30[0x91]; unsigned char fC1[6]; unsigned char fC7[6]; char padCD[0x27]; int fF4; char padF8[0x14]; };
struct Ent { int f0, f4, f8, fC, f10; };
struct Disp { char p0[0x480]; int f480; char p484[0x414]; Ent e[2]; char p8C0[0x40]; Ent *At(int i) { Ent *p = e; p += i; return p; } Ent *At2(int i) { return e + i; } };
inline int Cc(Disp *d, int i) { Ent *p = d->e; return p[i].fC; }
inline int C0(Disp *d, int i) { Ent *p = d->e; return p[i].f0; }
struct Battle { char pad0[0xBC]; int fBC; char padC0[0x4]; int fC4; char padC8[0x20]; int fE8; char padEC[0x4]; int fF0; Unit* units[4]; Side side[2]; char pad31C[0x8]; int f324; char pad328[0x4]; int f32C; char pad330[0x29]; unsigned char f359; char pad35A[0x86]; Disp* f3E0; char pad3E4[0x1C]; };
extern unsigned char D_08A28460;
extern int D_08A29338;
extern void *g_Sound;
void func_0886CBCC(Unit *, void *);
void func_08841500(Unit *);
int func_08826B4C(int);
Disp *func_0884C694(void);
void Layout_SetFlags(void *, int);
int func_0884F118(Battle *, void *);
int func_0884BA5C(void);
int func_0884BAA8(void);
void *EffectSystem_Create(int, int);
void Sound_PlaySeIndex(void *, int, bool, void *, int, int);
int func_08838020(Battle *);
void func_0883B434(Battle *);
int func_0884DFA4(Battle *, int);
void func_08838DA4(Battle *);
inline Unit *At(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline void Play(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
int func_0883B864(Battle *b)
{
    int res = 0;
    b->f324++;
    b->fC4++;
    int next = 0;
    if (b->f324 >= 6) {
        res = next = 1;
        b->fE8++;
        D_08A28460 = 0;
    }
    for (int i = 0; i < 2; i++) {
        Unit *u = At(b->units, i);
        if (u) {
            func_0886CBCC(u, 0);
            if (next)
                func_08841500(u);
            u->f124C = 0;
            u->f1250 = 0;
            u->f1254 = 0;
            b->side[i].fF4 = func_08826B4C(u->f0);
        } else
            b->side[i].fF4 = 0;
        Disp *d = func_0884C694();
        if (d) {
            if (next) {
                d->e[i].f4 = -1;
                d->e[i].f0 = -1;
                d->e[i].f8 = 0;
                d->e[i].fC = -1;
                d->e[i].f10 = 0;
                Layout_SetFlags(&d->f480, D_08A29338);
            } else
                d->e[i].f10 = 0;
        }
    }
    if (func_0884F118(b, 0))
        b->fF0 |= 1;
    if (next && b->fBC > 0 && b->fE8 >= b->fBC) {
        if (func_0884BA5C() && !func_0884BAA8())
            b->fF0 |= 2;
        else {
            b->fF0 |= 2;
            EffectSystem_Create(0x22C3000, 1);
            Play(0x35, 0);
        }
    }
    b->f32C = 0;
    if (!next && func_08838020(b)) {
        b->f32C |= 8;
        func_0883B434(b);
    } else if (!next && func_0884DFA4(b, b->f324)) {
        b->f32C |= 0x100;
        func_08838DA4(b);
    } else
        b->f32C |= 1;
    b->f359 = 0;
    if (next) {
        for (int i = 0; i < 2; i++) {
            Disp *d = b->f3E0;
            if (Cc(b->f3E0, i) != -1 && C0(b->f3E0, i) != -1) {
                d->e[i].f4 = -1;
                d->e[i].f8 = 0;
                d->e[i].fC = 2;
            }
            for (int j = 0; j < 6; j++) {
                b->side[i].f18[j] = b->side[i].cmd[j];
                b->side[i].fC7[j] = b->side[i].fC1[j];
            }
        }
    }
    return res;
}
}
