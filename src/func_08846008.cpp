struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *); void Vfpu_Vec3Add(V *, const V *, const V *); void Vfpu_Vec3Scale(V *, const V *, float); void Vfpu_Vec3Normalize(V *, const V *);
}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Add(V &o, const V &a, const V &b) { const V *q = &b; V r; Vfpu_Vec3Add(&r, &a, q); Copy(o, r); }
inline void Mul(V &o, const V &a, float k) { const V *q = &a; V r; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); }
inline void Nrm(V &o, const V &a) { V r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
struct SB; struct S;
struct Fl { int w[3]; };
struct Act { char pad0[0x180]; Fl f180[7]; char pad1D4[0x3DC]; unsigned char f5B0; char pad5B1[0x3]; };
struct SB { Act* f0; void* f4; SB* f8; char padC[0xC]; int f18; char pad1C[0x14]; V f30; V f40; int f50; int f54; char pad58[0x40]; int f98; char pad9C[0x4]; V fA0; V fB0; int fC0; int fC4; char padC8[0x20]; int fE8; char padEC[0x44]; float f130; int f134; int f138; char pad13C[0x1014]; V f1150; unsigned char f1160; char pad1161[0x77]; int f11D8; int f11DC; int f11E0; char pad11E4[0x4]; int f11E8; int f11EC; int f11F0; int f11F4; int f11F8; int f11FC; int f1200; int f1204; int f1208; int f120C; int f1210; int f1214; int f1218; int f121C; int f1220; int f1224; int f1228; int f122C; int f1230; int f1234; int f1238; int f123C; int f1240; int f1244; char pad1248[0x14]; int f125C; char pad1260[0x40]; int f12A0; char pad12A4[0x5C]; int f1300; char pad1304[0x74]; };
struct S : SB { void Up() { int *p = &f12A0; *p = *p + 1; } void PutPos(V *r) const { r->x = f30.x; r->y = f30.y; r->z = f30.z; } };
struct Battle { char pad0[0x324]; int f324; char pad328[0xE0]; int f408[4]; char pad418[0x8]; };
extern "C" {
void func_088673F8(S *, int, int, int); void func_088438D4(void *, int); Battle *Battle_Get(void); void func_08841F10(S *, int, int);
void Layout_PlayMotion(int *, int, int, int); void Actor_SetRotationVec(Act *, V *); void func_08845964(S *); void func_08809A64(Act *, float);
int func_0883FE08(int); int func_0883FE44(int); void func_0884106C(S *, V *); void func_08841E04(S *, int); void func_08843434(S *, int);
void func_08842C6C(S *, int, int, int, int, int); int func_088445A4(S *, int); void func_0884151C(S *, int, int); int func_0884BDEC(S *);
int func_08849080(S *, int); void func_08849554(S *, int, int); void func_0880B0E8(Act *, int); void Flag_Split(int, int *, int *);
void List_ClearNoFail_0899EFF8(int *); void List_ClearNoFail_0899FA78(int *); void List_ClearNoFail_0899F058(int *); void List_ClearNoFail_0899F0B8(int *); void List_ClearNoFail_0899F118(int *); void List_ClearNoFail_0899F178(int *); void List_ClearNoFail_0899F1D8(int *); void List_ClearNoFail_0899F238(int *); void List_ClearNoFail_0899F298(int *); void List_ClearNoFail_0899F2F8(int *); void List_ClearNoFail_0899F358(int *); void List_ClearNoFail_0899F3B8(int *); void List_ClearNoFail_0899F418(int *); void List_ClearNoFail_0899F478(int *); void List_ClearNoFail_0899F4D8(int *); void List_ClearNoFail_0899F538(int *); void List_ClearNoFail_0899F598(int *); void List_ClearNoFail_0899F5F8(int *); void List_ClearNoFail_0899F658(int *); void List_ClearNoFail_0899F6B8(int *); void List_ClearNoFail_0899F718(int *); void List_ClearNoFail_0899F778(int *); void List_ClearNoFail_0899F7D8(int *); void List_ClearNoFail_0899F838(int *); void List_ClearNoFail_0899F898(int *); void List_ClearNoFail_0899F8F8(int *); void List_ClearNoFail_0899F958(int *); void List_ClearNoFail_0899F9B8(int *); void List_ClearNoFail_0899FA18(int *);
}
struct Tb { char p[0x180]; Fl f180[7]; };
inline bool Bt(const int (*f)[3], int i, int n) { int w, k; Flag_Split(n, &w, &k); return (f[i][w] & (1 << k)) != 0; }
inline bool Any(Tb *u) { int n = 0; for (int i = 0; i < 7; i++) if (Bt((const int (*)[3])u->f180, i, 0x18)) n++; return n > 0; }
inline int Cmd(Battle *b, int i) { int *p = b->f408; p += i; return *p; }
inline void Vis(Act *a, unsigned char v) { a->f5B0 = v; }
extern "C" void func_08846008(S *s, int st, int arg)
{
    if (st < 0 || st >= 0x29) return;
    if ((st == 1 || st == 2) && (s->f18 == 0x28 || s->f18 == 0x27)) return;

    if (s->f18 == 0x19 && s->f8 && s->f8->f18 == 6 && s->f50 == 0x1F) func_088673F8((S *)s->f8, 0, 0, 0);
    if (s->f18 == 0x15 && s->f50 == 0x1F && s->f4) func_088438D4(s->f4, 0);
    if (s->f1160 && s->f50 != st && Battle_Get()) { s->f30 = s->f1150; func_08841F10(s, 1, 1); s->f1160 = 0; }

    int hit = 0;
    if (st == 0x1F) {
        int k = s->f18, cur = s->f50;
        if (k == 0x11 || k == 0x13 || k == 0x15 || k == 0x16 || k == 0x23 || k == 0x27 || k == 0x20 || k == 0x22 || k == 0x28 || k == 0x29 || k == 0x24 || k == 0x25 || k == 0x14 || k == 0x26 || k == 0x12 || k == 0x21 || k == 0x2D) hit = 1;
        if (cur != st) (*(int *)((char *)s + 0x12A0))++;
    }
    if ((s->f18 == 0x12 || s->f18 == 0x21) && st == 0x1F && s->f50 != st) Layout_PlayMotion(&s->f1300, 0, 1, 0);
    if ((s->f18 == 0x12 || s->f18 == 0x21) && (st == 0x1D)) hit = 1;
    if ((s->f18 == 0x24) && (st == 0x18 || st == 0x1A)) hit = 1;
    if ((s->f18 == 0x25) && (st == 0x18 || st == 0x1A)) hit = 1;
    if ((s->f18 == 0x26) && (st == 0x18 || st == 0x1A)) hit = 1;
    if ((s->f18 == 0x13) && (st == 0x1C)) hit = 1;
    if ((s->f18 == 0x14) && (st == 0x18)) hit = 1;
    if ((s->f18 == 0x22) && (st == 0x18 || st == 0x19)) hit = 1;
    if ((s->f18 == 0x23) && (st == 0x14 || st == 0x15 || st == 0x18 || st == 0x19 || st == 0x1A)) hit = 1;
    if ((s->f18 == 0x27 || s->f18 == 0x20) && (st == 0x18 || st == 0x1A)) hit = 1;
    if ((s->f18 == 0x29) && (st == 0x19)) hit = 1;
    if ((s->f18 == 0x28) && (st == 0x18 || st == 0x19 || st == 0x1A)) hit = 1;
    if ((s->f18 == 0x10) && (st == 0x19)) hit = 1;
    if ((s->f18 == 0x61 || s->f18 == 0x62 || s->f18 == 0x63 || s->f18 == 0x64 || s->f18 == 0x65) && (st == 0x18)) hit = 1;
    if ((s->f18 == 0x11) && (st == 0x1A || st == 0x1B)) hit = 1;
    if (hit && !s->f1160) {
        V t, z; V *pt = &t, *pz = &z;
        s->f1160 = 1; s->PutPos(&t);
        s->f1150 = t;
        z.x = 0.0f; z.y = 0.0f; z.z = 0.0f;
        s->f30 = z;
        t.x = 0.0f; t.y = 0.0f; t.z = 0.0f;
        s->f40 = t;
        Actor_SetRotationVec(s->f0, &s->f40);
        func_08841F10(s, 0, 0);
        func_08845964(s);
    }
    if (s->f18 == 0x12 && st == 0x1C) {
        Battle *b = Battle_Get();
        if (b) { int c = Cmd(b, b->f324); if (c != 11 && c != 12) func_088673F8(s, 0, 1, 0); }
    }
    if (!(s->f50 >= 0x24 && s->f50 < 0x29)) s->f54 = s->f50;
    s->f50 = st;
    s->f98 = 0;
    List_ClearNoFail_0899EFF8(&s->fE8);
    List_ClearNoFail_0899FA78(&s->f125C);
    List_ClearNoFail_0899F058(&s->f11D8);
    List_ClearNoFail_0899F0B8(&s->f11DC);
    List_ClearNoFail_0899F118(&s->f11E0);
    List_ClearNoFail_0899F178(&s->f11E8);
    List_ClearNoFail_0899F1D8(&s->f11EC);
    List_ClearNoFail_0899F238(&s->f11F0);
    List_ClearNoFail_0899F298(&s->f11F4);
    List_ClearNoFail_0899F2F8(&s->f11F8);
    List_ClearNoFail_0899F358(&s->f11FC);
    List_ClearNoFail_0899F3B8(&s->f1200);
    List_ClearNoFail_0899F418(&s->f1204);
    List_ClearNoFail_0899F478(&s->f1208);
    List_ClearNoFail_0899F4D8(&s->f120C);
    List_ClearNoFail_0899F538(&s->f1210);
    List_ClearNoFail_0899F598(&s->f1214);
    List_ClearNoFail_0899F5F8(&s->f1218);
    List_ClearNoFail_0899F658(&s->f121C);
    List_ClearNoFail_0899F6B8(&s->f1220);
    List_ClearNoFail_0899F718(&s->f1224);
    List_ClearNoFail_0899F778(&s->f1228);
    List_ClearNoFail_0899F7D8(&s->f122C);
    List_ClearNoFail_0899F838(&s->f1230);
    List_ClearNoFail_0899F898(&s->f1234);
    List_ClearNoFail_0899F8F8(&s->f1238);
    List_ClearNoFail_0899F958(&s->f123C);
    List_ClearNoFail_0899F9B8(&s->f1240);
    List_ClearNoFail_0899FA18(&s->f1244);
    s->f138 = 0;
    func_08809A64(s->f0, 1.0f);
    switch (st) {
    case 1: case 2:
        s->fC0 = 0; s->fC4 = s->f134; s->fA0 = s->f30;
        if (s->f50 == 1) {
            if (!func_0883FE08(s->f18)) { V p, h, n, d; V *w = &d, *pp = &p; func_0884106C(s, w); Nrm(n, d); Mul(h, n, s->f130); Add(p, s->f30, h); s->fB0 = p; }
            else func_08841E04(s, 0x3EB);
        } else if (!func_0883FE44(s->f18)) { V p, h, m, n, d; V *w = &d, *pp = &p; func_0884106C(s, w); Nrm(n, d); m.x = -n.x; m.y = -n.y; m.z = -n.z; Mul(h, m, s->f130); Add(p, s->f30, h); s->fB0 = p; }
    case 3: break;
    case 6: func_08843434(s, 4); break;
    case 8: if (s->f18 == 0x29) func_08842C6C(s, 0x336601E, 0, -1, 1, 4); break;
    }
    int ac = arg; if (ac == 0) ac = func_088445A4(s, s->f50);
    if (ac != 0x3E8) func_0884151C(s, ac, 0);
    Vis(s->f0, 0);
    if (s->f50 >= 0x24 && s->f50 < 0x29) func_08845964(s);
    if (s->f50 == 4 && func_0884BDEC(s) && !Any((Tb *)s)) func_08849080(s, 7);
    else if (s->f50 == 7 && func_0884BDEC(s)) func_08849554(s, 0x15, 0);
    else if (s->f50 == 6) func_08849554(s, 9, 0);
    if (s->f50 == 4 || s->f50 == 5) func_0880B0E8(s->f0, 1);
    else if (s->f54 == 4 || s->f50 == 5) { if (Battle_Get()) func_0880B0E8(s->f0, 2); else func_0880B0E8(s->f0, 0); }
}
