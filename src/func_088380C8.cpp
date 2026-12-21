extern "C" {
struct Unit { char p[0x138]; int f138; };
struct Battle { char p[0xF4]; Unit *units[4]; char q[0x220]; int f324, f328, f32C; char r[0xB0]; void *hud; };
extern void *D_08A27468;
int func_088423E0(Unit *);
void func_08857ABC(void *, int, int);
void func_088673F8(Unit *, int, int, int);
void func_0886A2D0(Unit *, int, int, int);
int func_0884F118(Battle *, int);
void func_0882FBE0(void *, int, int);
void func_0882D370(void *, int, int);
void func_0882D320(void *, int);
int func_088384D8(Battle *);
void func_088384FC(Battle *);
int func_08838020(Battle *);
void func_0883B434(Battle *);
int func_0884DFA4(Battle *, int);
void func_08838DA4(Battle *);
inline Unit *At(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
int func_088380C8(Battle *b)
{
    int r = 0;
    int n = 0;
    int i = 0;
    Unit **units = b->units;
    for (; i < 4; i++) {
        int has = At(units, i) != 0;
        if (has) {
            Unit *u = At(units, i);
            if (u->f138 == 0 && func_088423E0(u))
                n++;
            if (u->f138 == -1)
                n++;
        } else
            n++;
    }
    if (n >= 4) {
        func_08857ABC(b->hud, 0, 0);
        func_088673F8(units[0], 0, 4, 0);
        func_088673F8(units[0], 1, 5, 0);
        func_0886A2D0(units[0], 0, 0, 0);
        func_0886A2D0(units[0], 0, 3, 0);
        if (!func_0884F118(b, 0)) {
            func_0882FBE0(D_08A27468, 2, 0);
            func_0882D370(D_08A27468, 1, 1);
            func_0882D320(D_08A27468, 4);
            b->f32C &= ~8;
            if (func_088384D8(b)) {
                b->f32C |= 0x20;
                func_088384FC(b);
            } else if (func_08838020(b)) {
                b->f32C |= 8;
                func_0883B434(b);
            } else if (func_0884DFA4(b, b->f324)) {
                b->f32C |= 0x100;
                func_08838DA4(b);
            } else {
                b->f32C |= 1;
            }
        }
    }
    return r;
}
}
