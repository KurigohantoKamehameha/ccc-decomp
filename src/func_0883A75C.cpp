extern "C" void func_08856834(int *, int, int, int);
extern "C" {
struct Unit { int f0; char pad4[0x1134]; int f1138; char pad113C[0x4]; int f1140; };
struct Side { char pad0[0xBC]; int fBC; char padC0[0x1]; unsigned char fC1[6]; char padC7[0x9]; int fD0; int fD4; char padD8[0x34]; };
struct Hud { char pad0[0x480]; int f480; char pad484[0x29C]; int f720; char pad724[0x4]; int f728; char pad72C[0xD4]; };
struct Battle { int W() const { return f454; } char pad0[0xF4]; Unit* units[4]; Side side[2]; char pad31C[0x8]; int f324; char pad328[0x8]; int f330[2]; int f338[2]; char pad340[0xA0]; Hud* f3E0; char pad3E4[0x70]; int f454; unsigned char f458; char pad459[0x3]; };
extern Battle *g_Battle;
extern char D_089B08C8[1], D_089B08D4[1];
int func_08837338(int); int func_08837374(int); void func_0884DC30(Battle *, int);
int func_088285D0(int, int, int, int); int Var_AddClamp(int, int, int, int);
void func_0883E224(Battle *, int, int); int func_0884BE5C(int, int);
char *ChaData_Text0(int); char *ChaData_Text1(int); int strcmp(const char *, const char *);
void func_08857ABC(Hud *, char *, bool); int func_088372C0(int, int);
int func_0884F3B0(Battle *, int, int, int, bool, bool);
void Layout_ShowPartNamed(int *, char *, int); void Layout_SetPartNamed(int *, char *, int);
inline Unit *At(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline bool Fl(Unit *u, int m) { return (u->f1140 & m) != 0; }
int func_0883A75C(Battle *b, int idx, int arg)
{
    Unit *u = At(b->units, idx);
    int res = 0; Unit *t;
    b->f454 = -1; b->f458 = 0;
    if (func_08837338(b->side[idx].fBC) || b->side[idx].fBC == 0x1F) {
        b->side[idx].fD4 = 0;
        b->side[idx].fD0 = 0;
        func_0884DC30(b, 0);
        int r;
        if (b->side[idx].fBC == 0x1F) {
            r = func_088285D0(u->f0, 10, 1, 0);
            if (idx == 0) Var_AddClamp(0x29, 1, 0, 0x98967F);
            b->f458 = 1;
        } else {
            int kd = func_08837374(b->side[idx].fBC); r = func_088285D0(u->f0, kd, 1, 0);
            if (idx == 0) Var_AddClamp(0x2B, 1, 0, 0x98967F);
        }
        func_0883E224(g_Battle, idx, r);
        b->f330[idx] |= 1;
        if (!func_0884BE5C(idx, 1)) {
            char *t = ChaData_Text0(r); bool diff = strcmp(t, ChaData_Text1(r)) != 0;
            func_08857ABC(b->f3E0, ChaData_Text1(r), diff);
        }
        b->side[idx].fC1[b->f324] = 1;
        b->f454 = idx;
    } else {
        int fl = b->f330[idx]; int cmd; int w = fl & 0x20;
        bool go = false; if (w) go = true; else if (b->f338[idx] == 0) go = true;
        if (go) {
            bool x; if (Fl(u, 0x10) && !(fl & 8)) x = true; else x = false;
            bool y = true; if (arg != 0) y = w == 0;
            cmd = b->side[idx].fBC; if (x && y && cmd == 8) {
                int e = idx == 0;
                int ck = b->side[e].fBC; t = At(b->units, e); int v = func_088372C0(ck, t->f1138);
                switch ((b->side[idx].fD4 - 1) % 3) {
                case 1: b->f330[idx] |= 0x20; b->f338[idx] = v + 9; break;
                case 2: b->f330[idx] |= 0x20; b->f338[idx] = v + 9; break;
                }
                cmd = b->side[idx].fBC; b->side[idx].fBC = cmd;
            }
            res = func_0884F3B0(b, idx, b->side[idx].fBC, 1, x, y);
        }
    }
    Hud *h = b->f3E0;
    if (h && h->f720 < 0) { int who = -1; int part = -1; int on = 0; if (b->f458) { who = b->W(); part = 0x1F400C9; on = 1; } else { who = b->W(); part = 0x1F400C8; } if (who != -1 && part != -1) { func_08856834(&h->f720, on != 0, who, part);
            if (who == 0) {
                Layout_ShowPartNamed(&b->f3E0->f480, D_089B08C8, 1);
                Layout_ShowPartNamed(&b->f3E0->f480, D_089B08D4, 0);
                Layout_SetPartNamed(&b->f3E0->f480, D_089B08C8, b->f3E0->f728);
            } else if (who == 1) {
                Layout_ShowPartNamed(&b->f3E0->f480, D_089B08D4, 1);
                Layout_ShowPartNamed(&b->f3E0->f480, D_089B08C8, 0);
                Layout_SetPartNamed(&b->f3E0->f480, D_089B08D4, b->f3E0->f728);
            }
        }
    }
    return res;
}
}
