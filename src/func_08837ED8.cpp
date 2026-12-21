extern "C" {
struct Unit;
struct Flags { unsigned int v; void Clear(unsigned int m) { v &= ~m; } };
struct Battle { char p[0xF4]; Unit *units[4]; char q[0x228]; unsigned int f32C; void Clear(unsigned int m) { f32C &= ~m; } char r[0x48]; int cur; char t[0x64]; int f3E0; };
int func_088423E0(Unit *);
void func_08857ABC(int, int, int);
int func_0884F118(Battle *, int);
int func_088384D8(Battle *);
void func_088384FC(Battle *);
int func_08838AF4(Battle *);
void func_08838AFC(Battle *);
int func_08838304(Battle *);
void func_08838358(Battle *);
int func_0883B864(Battle *);
inline Unit *At(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
int func_08837ED8(Battle *b)
{
    int r = 0;
    Unit *unit = At(b->units, b->cur);
    if (unit && func_088423E0(unit)) {
        b->cur = -1;
        func_08857ABC(b->f3E0, 0, 0);
        if (!func_0884F118(b, 0)) {
            b->Clear(4);
            b->Clear(0x80);
            if (func_088384D8(b)) {
                b->f32C |= 0x20;
                func_088384FC(b);
            } else if (func_08838AF4(b)) {
                b->f32C |= 0x40;
                func_08838AFC(b);
            } else if (func_08838304(b)) {
                b->f32C |= 0x10;
                func_08838358(b);
            } else
                r = func_0883B864(b);
        }
    }
    return r;
}
}
