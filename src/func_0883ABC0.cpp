struct Unit { int f0; Unit *f4; char _0[0x10]; int f18; char _1[0x10C]; int f128; char _2[0x50]; int f17C; char _3[0xFBC]; int f113C, f1140; char _4[0x94]; int e[28]; };
struct Ls { Unit *u[4]; Unit *At(int i) const { if (i < 0 || i >= 4) return 0; return u[i]; } };
struct Q { int f0[48]; char _0; bool fC1[15]; int fD0, fD4; int r[13]; };
struct T { int a, b, c; };
struct Ar { int v[11]; int At(int i) const { return v[i]; } };
struct S { char pad0[0x4C]; int f4C; char pad50[0xA4]; Ls fF4; Q f104[2]; char pad31C[0x8]; int f324; char pad328[0x4]; int f32C; int f330[2]; int f338[2]; char pad340[0x38]; int f378; char pad37C[0x8]; int f384; char pad388[0x44]; int f3CC; char pad3D0[0x10]; int* f3E0; T f3E4[2]; char pad3FC[0xC]; Ar f408; };
struct Mg;
extern "C" { extern Mg *D_08A27468; void List_ClearNoFail_0899F058(int *); void List_ClearNoFail_0899F0B8(int *); void List_ClearNoFail_0899F178(int *); void List_ClearNoFail_0899F298(int *); void List_ClearNoFail_0899F2F8(int *); void List_ClearNoFail_0899F358(int *); void List_ClearNoFail_0899F3B8(int *); void List_ClearNoFail_0899F5F8(int *); void List_ClearNoFail_0899F658(int *); void List_ClearNoFail_0899F6B8(int *); void List_ClearNoFail_0899F7D8(int *); void List_ClearNoFail_0899F598(int *); void List_ClearNoFail_0899F238(int *); void List_ClearNoFail_0899F898(int *); void List_ClearNoFail_0899F8F8(int *); void List_ClearNoFail_0899F958(int *); void List_ClearNoFail_0899F9B8(int *); void List_ClearNoFail_0899FA18(int *); int func_0883A75C(S *, int, int); void func_08840E80(Unit *); void func_088438D4(Unit *, int); int func_088423E0(Unit *); void func_08857ABC(int *, int, int); bool func_0884F118(S *, bool); int func_088373B0(int); void func_0884F5B0(S *, int, int, int); void func_08869624(Unit *, int, int, int, int);
int func_0884F3B0(S *, int, int, bool, bool, bool); void func_08863500(Unit *); int func_088423AC(Unit *); void func_0882D8BC(Mg *, int); int func_08837C9C(S *, int); int func_0883CD00(void); int func_088384D8(S *); void func_088384FC(S *); void func_08837CE0(S *); int func_08838AF4(S *); void func_08838AFC(S *); int func_08838304(S *); void func_08838358(S *); int func_0883B864(S *); }
inline void Kill(Unit *u) { List_ClearNoFail_0899F058(&u->e[0]); List_ClearNoFail_0899F0B8(&u->e[1]); List_ClearNoFail_0899F178(&u->e[4]); List_ClearNoFail_0899F298(&u->e[7]); List_ClearNoFail_0899F2F8(&u->e[8]); List_ClearNoFail_0899F358(&u->e[9]); List_ClearNoFail_0899F3B8(&u->e[10]); List_ClearNoFail_0899F5F8(&u->e[16]); List_ClearNoFail_0899F658(&u->e[17]); List_ClearNoFail_0899F6B8(&u->e[18]); List_ClearNoFail_0899F7D8(&u->e[21]); List_ClearNoFail_0899F598(&u->e[15]); List_ClearNoFail_0899F238(&u->e[6]); List_ClearNoFail_0899F898(&u->e[23]); List_ClearNoFail_0899F8F8(&u->e[24]); List_ClearNoFail_0899F958(&u->e[25]); List_ClearNoFail_0899F9B8(&u->e[26]); List_ClearNoFail_0899FA18(&u->e[27]); }
inline bool Pos(int v) { return v > 0; }
extern "C" int func_0883ABC0(S *s)
{
    int res = 0; bool b5 = 0; bool b4 = 0;
    for (int i = 0; i < 2; i++) {
        int fl = s->f330[i];
        if (fl & 4) continue;
        Unit *u = s->fF4.At(i); Unit *t = u->f4;
        if (u->f17C > 0) { s->f330[i] = fl | 4; continue; }
        if (s->f338[i]) s->f338[i]--;
        if (fl & 0x400) { if (s->f338[i] <= 0) { s->f330[i] = fl & ~0x400; s->f330[i] |= 4; } }
        else if (fl & 0x200) {
            if (s->f338[i] < 2) {
                if (s->f408.At(s->f324) == 0xB || s->f408.At(s->f324) == 0xC) {
                    func_0883A75C(s, i, 0); s->f330[i] &= ~0x200; u->f1140 |= 0x10; func_08840E80(u); s->f330[i] |= 1;
                } else {
                    func_088438D4(t, 0); func_0883A75C(s, i, 0); s->f330[i] &= ~0x200; u->f1140 |= 0x10; func_08840E80(u); s->f330[i] |= 1;
                }
            }
        } else if (fl & 0x40) { if (s->f338[i] <= 0) { s->f330[i] = fl & ~0x40; s->f330[i] |= 4; b5 = 1; } }
        else if (fl & 0x80) {
            if (func_088423E0(t)) {
                func_08857ABC(s->f3E0, 0, 0);
                if (!func_0884F118(s, 1)) {
                    s->f330[i] &= ~0x80;
                    Unit *a = s->fF4.At(i); a->f1140 |= 0x10;
                    if (func_0883A75C(s, i, 0)) {
                        int v = func_088373B0(s->f104[i].f0[s->f324]);
                        s->f104[i].fC1[s->f324] = 1; s->f104[i].fD0++; s->f104[i].fD4++;
                        func_0884F5B0(s, i, v, s->f104[i].fD4);
                        s->f3E4[i].a = 1; s->f3E4[i].b = 1; s->f3E4[i].c = -1;
                    } else s->f104[i].fC1[s->f324] = 1;
                } else b4 = true;
            }
        } else if (u->f113C & 1) s->f330[i] = fl | 4;
        else if (fl & 0x20) {
            bool k = 0;
            if (!(fl & 8)) if (!(fl & 0x100)) if (s->f338[i] == 8) { k = 1; func_08869624(t, 0xC, 0, 0, 0); Kill(t); t->f1140 &= ~0x10; }
            if (s->f338[i] <= 0) {
                if (!(s->f330[i] & 8)) {
                    if (s->f330[i] & 0x100) s->f330[i] |= 1;
                    else if (!func_0884F118(s, 1)) {
                        int a = 9;
                        switch ((s->f104[i].fD4 - 1) % 3) { case 0: a = 9; break; case 1: a = 0xA; break; case 2: a = 0xB; break; }
                        func_0884F3B0(s, i, a, 1, 1, 1); func_0884F5B0(s, i, 1, s->f104[i].fD4);
                    } else b4 = true;
                }
                s->f330[i] &= ~0x20;
            }
            if (k) func_08863500(u);
        } else { int e2; int e1 = fl & 1; if (!e1 && (e2 = fl & 2, !e2) && s->f338[i] <= 0) {
            if (func_0883A75C(s, i, 0)) { int v = func_088373B0(s->f104[i].f0[s->f324]); func_0884F5B0(s, i, v, s->f104[i].fD4); }
        } else if ((fl & 2) || (fl & 1)) { if (func_088423E0(u)) s->f330[i] |= 4; } }
    }
    int n = 0; Unit *a;
    if (!(s->f3CC & 1) && !(s->f3CC & 2)) for (int i = 0; i < 2; i++) if ((s->f330[i] & 4) && !func_088423AC(s->fF4.At(i)) && (a = s->fF4.At(i), !Pos(a->f128))) n++;
    int go = 0; if (n >= 2 || b4 || s->f384) go = 1; if (go) {
        func_08857ABC(s->f3E0, 0, 0);
        if (b5) func_0882D8BC(D_08A27468, s->fF4.At(0)->f18);
        if (!func_0884F118(s, 0)) {
            s->f32C &= ~2; s->f378 = -1;
            for (int j = 0; j < 2; j++) if (func_08837C9C(s, j)) { s->f378 = j; break; }
            int k = func_0883CD00();
            if (s->f324 + 1 >= 6 && (k == 1 || k == 2)) s->f4C--;
            if (func_088384D8(s)) { s->f32C |= 0x20; func_088384FC(s); }
            else if (s->f378 != -1) func_08837CE0(s);
            else if (func_08838AF4(s)) { s->f32C |= 0x40; func_08838AFC(s); }
            else if (func_08838304(s)) { s->f32C |= 0x10; func_08838358(s); }
            else res = func_0883B864(s);
        }
    }
    return res;
}
