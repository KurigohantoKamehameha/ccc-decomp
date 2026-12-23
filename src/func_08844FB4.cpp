#include "game/stl.h"
#include "game/actor.h"
extern "C" { void *Mem_NewArray(int); void *__vec_new(void *, int, int, void *(*)(void *)); void *Script_Init(void *); }
struct G { int a, b, c, d, e, f, g, h; };
struct Ev { int a, b, c; int x[6]; int y[6]; G g; int f5C, f60; Ev() { g.a = g.b = g.c = g.d = g.e = g.f = g.g = g.h = 0; a = 0; b = c = 0; f60 = 0; int i; for (i = 0, f5C = 0; i < 6; i++) { x[i] = 0; y[i] = 0; } } };
struct Hd { int a, b, c, d, e, f, g, h, i; void Set(const Hd *p) { a = p->a; b = p->b; c = p->c; d = p->d; e = p->e; f = p->f; g = p->g; h = p->h; i = p->i; } };
struct UnitScript { char pad0[0x8]; int f8; char padC[0x38]; int* f44; int f48; int* f4C; char pad50[0x28]; int f78; UnitScript* f7C; int f80; char pad84[0x50]; UnitScript* fD4; char padD8[0x8]; };
struct Sc : UnitScript { Sc() { Script_Init(this); } void *operator new(unsigned int n) { return Mem_New(n); } };

struct Unit { Actor* f0; char pad4[0xC]; int f10; int f14; int f18; int f1C; int f20; int f24; char pad28[0x118]; int f140; int f144; int f148; int f14C; int f150; int f154; char pad158[0xFD0]; UnitScript* f1128; int* f112C; int* f1130; int* f1134; int* f1138; char pad113C[0x74]; Hd f11B0; List<Ev> f11D4; char pad11D8[0xC]; bool f11E4; char pad11E5[0x63]; bool f1248; char pad1249[0x12F]; List<int> f1378; char pad137C[0x14]; };
struct Bt { char pad0[0x54]; int f54; };
struct Bg { char pad0[0x104]; float f104[3]; };
extern "C" { Actor *Chara_LoadModel(int, int, int, int, int, bool, int, int, int, int, int, bool, bool, bool, bool); void func_08826A68(Actor *); void Chara_LoadMotion(Actor *); int func_0882771C(Actor *); int func_08821F2C(int); int Chara_GetSlot(int); int sprintf(char *, const char *, ...); void Script_LoadFile(UnitScript *, const char *); void func_08841760(Unit *, int); void Script_Update(UnitScript *, int); int Chara_GetKind(Actor *); int func_0883FE94(int); void func_08841F10(Unit *, int, int); void func_0886CDEC(Unit *); void func_0886CE34(Unit *); void func_088448AC(Unit *, int); void List_ClearNoFail_0899FE98(List<int> *); int File_Load(const char *, int, int, int, int, int); void func_089565E8(int, int, int); void Chara_LoadCamBank(Unit *); void Actor_SetPos(Actor *, float, float, float); Bt *Battle_Get(void); Bg *BgField_Get(void); void func_0886C598(Unit *); void func_088412E8(Unit *, float, const char *, const char *); void func_0883DCF8(int, const char *); void func_0883DD60(int, int, int); void func_08842C6C(Unit *, int, int, int, int, int); void Chara_SetDeathTextures(void *, int);
extern const char D_089B0A78[1], D_089B0A98[1], D_089B0AB0[1], D_089B0ACC[1], D_089B0AE4[1]; }
inline void Mv(Unit *s, int bit, int v) { int k = s->f14; int o = s->f150; func_0886C598(s); s->f150 = o; s->f140 |= bit; s->f144 = 3; s->f148 = -1; s->f14C = v; s->f154 = k; }
inline const int &Rf(const int &x) { return x; }
extern "C" void func_08844FB4(Unit *s, int id, int a2, int a3, int a4, int a5, int a6)
{
    s->f18 = id; s->f1C = a2;
    int kd;
        if (s->f14 == 0) kd = 0; else if (s->f14 == 1) kd = 2; else if (s->f14 == 2) kd = 1; else if (s->f14 == 3) kd = 3; else kd = 4; Actor *m = Chara_LoadModel(0, kd, Rf(s->f18), -1, Rf(s->f1C), 0, a3, a4, 0, a5, a6, 0, 0, 0, 0);
    if (m) {
        s->f0 = m; func_08826A68(m); Chara_LoadMotion(s->f0);
        if (s->f14 < 2) s->f20 = s->f18 < 0x2F ? 1 : 3; else if (s->f14 < 4) s->f20 = 2;
        s->f24 = func_0882771C(s->f0);
        s->f11E4 = s->f20 != 2;
        s->f1128 = new Sc;
        char buf[0x100];
        sprintf(buf, D_089B0A78, Chara_GetSlot(func_08821F2C(s->f18)));
        Script_LoadFile(s->f1128, buf);
        s->f1128->f8 = s->f1128->f80;
        s->f1128->f48 = 2;
        s->f1128->f4C = (int *)Mem_NewArray(s->f1128->f48 * 4);
        s->f1128->f4C[0] = s->f14;
        s->f112C = (int *)((char *)s->f1128->f44 + s->f1128->f44[2]);
        s->f1138 = (int *)((char *)s->f1128->f44 + s->f1128->f44[3]);
        s->f1130 = (int *)((char *)s->f1128->f44 + s->f1128->f44[4]);
        s->f1134 = (int *)((char *)s->f1128->f44 + s->f1128->f44[5]);
        s->f1128->f78 = 2;
        s->f1128->f7C = (UnitScript *)__vec_new(0, s->f1128->f78, 0xE0, Script_Init);
        for (int i = 0; i < s->f1128->f78; i++) { s->f1128->f7C[i].fD4 = s->f1128; s->f1128->f7C[i].f44 = s->f1128->f44; }
        func_08841760(s, 0); Script_Update(s->f1128, 1);
        if (Chara_GetKind(s->f0) == 1 || Chara_GetKind(s->f0) == 2) {
            int x = func_0883FE94(s->f1C) + 6;
            int *q = s->f1128->f44; q = (int *)((char *)q + q[x]);
            if (q) {
                const int *p = q; q += 9; s->f11B0.Set((Hd *)p);
                while (*q != -1) {
                    Ev e;
                    e.a = q[0]; e.b = q[1]; e.c = q[2];
                    e.x[0] = q[3]; e.y[0] = q[4]; e.x[1] = q[5]; e.y[1] = q[6]; e.x[2] = q[7]; e.y[2] = q[8]; e.x[3] = q[9]; e.y[3] = q[10]; e.x[4] = q[11]; e.y[4] = q[12]; e.x[5] = q[13]; e.y[5] = q[14];
                    e.g.a = q[15]; e.g.b = q[16]; e.g.c = q[17]; e.g.d = q[18]; e.g.e = q[19]; e.g.f = q[20]; e.g.g = q[21]; e.g.h = q[22]; e.f5C = q[23]; e.f60 = q[24];
                    s->f11D4.push_back(e);
                    q += 25;
                }
            }
        }
        func_08841F10(s, 1, 1);
        if (s->f14 == 1) func_0886CDEC(s);
        func_0886CE34(s); func_088448AC(s, 0); List_ClearNoFail_0899FE98(&s->f1378);
        { char b2[0x100];
        sprintf(b2, D_089B0A98, Chara_GetSlot(s->f18));
        int h = File_Load(b2, 0, 0, -1, 0, 0); s->f1378.push_back(h); func_089565E8(h, 0, 0); } Chara_LoadCamBank(s);
        { int n = s->f18; if (n == 0x39 || n == 0x3A || n == 0x3B || n == 0x3C || n == 0x3D) { Actor_SetPos(s->f0, 0.0f, -0.3f, 0.0f); }
        else if (n == 0x43 || n == 0x44 || n == 0x45 || n == 0x46 || n == 0x47) { Actor_SetPos(s->f0, 0.0f, -0.3f, 0.0f); }
        else if (n == 0x4D || n == 0x4E || n == 0x4F || n == 0x50 || n == 0x51) { Actor_SetPos(s->f0, 0.0f, -0.3f, 0.0f); }
        else if (n == 0x35) { Actor_SetPos(s->f0, 0.0f, -0.3f, 0.0f); }
         }
Bt *bt = Battle_Get();
        if (bt) {
            float *pos = 0; Bg *g = BgField_Get(); if (g) pos = g->f104;
            if (pos) {
                int x = (int)pos[0], y = (int)pos[1], z = (int)pos[2];
                if (bt->f54 & 0x40000) { if (s->f14 == 0) Mv(s, 4, x); }
                else if (bt->f54 & 0x80000) { if (s->f14 == 0) Mv(s, 8, y); }
                else if (bt->f54 & 0x100000) { if (s->f14 == 0 || s->f14 == 1) Mv(s, 0x10, z); }
            }
        }
        if (s->f18 == 0x28) { s->f1248 = 1; func_088412E8(s, 0.1f, D_089B0AB0, D_089B0ACC); func_0883DCF8(s->f10, D_089B0AE4); func_0883DD60(s->f10, 0, 1); func_08842C6C(s, 0x335200F, 999, -1, 4, 0x100); }
        if (a6 == 2 && s->f18 == 0x18) Chara_SetDeathTextures(m->textures, 1);
    }
}
