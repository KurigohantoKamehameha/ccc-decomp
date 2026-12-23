struct __attribute__((aligned(16))) V { float x, y, z; int w; };
struct __attribute__((aligned(16))) Va { float x, y, z, w; };
struct Actor { char p0[0x14]; int f14, f18, f1C; char p20[0xC]; int f2C; char p30[0x10]; int f40; char p44[8]; int f4C; char p50[0x2C]; int f7C; char p80[0x58]; int fD8, fDC; char pE0[0x260]; int f340; char p344[0x84]; int f3C8; char p3CC[4]; int f3D0, f3D4; char p3D8[8]; int f3E0, f3E4, f3E8, f3EC; char p3F0[0x4EC]; int *f8DC; char p8E0[0x50]; Actor *f930, *f934; char p938[0xE8]; V pos; };
struct Save { char p0[8]; int f8; char pC[0x18]; int f24; char p28[0x40]; int f68; char p6C[0xC]; int f78; };
struct State { char p0[0x1C]; int f1C; char p20[8]; int f28; };
struct Fld { char p0[0x74]; int f74; };
extern "C" {
extern Save g_Save; extern State g_GameState; extern const char D_089AF430[1], D_089AF438[1];
float func_08826FE4(Actor *); float func_0882757C(Actor *); Actor *func_08808DFC(Actor *); int func_08821684(void); int func_088DBC54(int, int);
int Flag_Get(int); void Flag_Set(int, int); Actor *Actor_FindByKind(int); Actor *Actor_FindByName(const char *); void *func_089617B4(void); int func_08918F5C(void *, const V *, const V *);
void Vfpu_Vec3Sub(void *, const void *, const void *); float Vfpu_Sqrtf(float); Actor *func_08829A90(Actor *, float *, int, const char *); void *func_088DBA64(V *, int, int, float *);
int func_0882171C(Actor *, int); int func_08805944(void); int func_088C119C(void); int func_0896AF14(int); int func_089682E8(void); int func_0881B9B0(Actor *); int Var_Get(int);
int func_0896B6E4(void); int func_0896B8A0(void); Fld *Field_Get(void); void func_089682AC(int);
}
inline Actor *Foe(Actor *s) { return Actor_FindByKind((s->f18 ^ 1) * 2); }
inline void Sub(V &o, const V &a, const V &b) { Va r; Vfpu_Vec3Sub(&r, &a, &b); o.x = r.x; o.y = r.y; o.z = r.z; }
extern "C" int func_0881C4E8(Actor *s, int op, int v)
{
    switch (op) {
    case 0x0: if (s->f3E0 > v) return 1; break;
    case 0x1: if (s->f3E0 < v) return 1; break;
    case 0x2: if (s->f3E0 >= v) return 1; break;
    case 0x3: if (s->f3E0 <= v) return 1; break;
    case 0x4: if (s->f3E0 == v) return 1; break;
    case 0x5: if (s->f3E4 > v) return 1; break;
    case 0x6: if (s->f3E4 < v) return 1; break;
    case 0x7: if (s->f3E4 >= v) return 1; break;
    case 0x8: if (s->f3E4 <= v) return 1; break;
    case 0x9: if (s->f3E4 == v) return 1; break;
    case 0xA: if (g_GameState.f28 > v) return 1; break;
    case 0xB: if (g_GameState.f28 < v) return 1; break;
    case 0xC: if (g_GameState.f28 >= v) return 1; break;
    case 0xD: if (g_GameState.f28 <= v) return 1; break;
    case 0xE: if (g_GameState.f28 == v) return 1; break;
    case 0xF: if (func_08826FE4(s) > v) return 1; break;
    case 0x10: if (func_08826FE4(s) < v) return 1; break;
    case 0x11: if (func_08826FE4(s) >= v) return 1; break;
    case 0x12: if (func_08826FE4(s) <= v) return 1; break;
    case 0x13: if (func_08826FE4(s) == v) return 1; break;
    case 0x14: if (func_0882757C(s) > v) return 1; break;
    case 0x15: if (func_0882757C(s) < v) return 1; break;
    case 0x16: if (func_0882757C(s) >= v) return 1; break;
    case 0x17: if (func_0882757C(s) <= v) return 1; break;
    case 0x18: if (func_0882757C(s) == v) return 1; break;
    case 0x19: { Actor *t = func_08808DFC(s); if (!t) break; if (func_08826FE4(t) > v) return 1; break; }
    case 0x1A: { Actor *t = func_08808DFC(s); if (!t) break; if (func_08826FE4(t) < v) return 1; break; }
    case 0x1B: { Actor *t = func_08808DFC(s); if (!t) break; if (func_08826FE4(t) >= v) return 1; break; }
    case 0x1C: { Actor *t = func_08808DFC(s); if (!t) break; if (func_08826FE4(t) <= v) return 1; break; }
    case 0x1D: { Actor *t = func_08808DFC(s); if (!t) break; if (func_08826FE4(t) == v) return 1; break; }
    case 0x1E: { Actor *t = func_08808DFC(s); if (!t) break; if (func_0882757C(t) > v) return 1; break; }
    case 0x1F: { Actor *t = func_08808DFC(s); if (!t) break; if (func_0882757C(t) < v) return 1; break; }
    case 0x20: { Actor *t = func_08808DFC(s); if (!t) break; if (func_0882757C(t) >= v) return 1; break; }
    case 0x21: { Actor *t = func_08808DFC(s); if (!t) break; if (func_0882757C(t) <= v) return 1; break; }
    case 0x22: { Actor *t = func_08808DFC(s); if (!t) break; if (func_0882757C(t) == v) return 1; break; }
    case 0x23: if (func_08821684() > v) return 1; break;
    case 0x24: if (func_08821684() < v) return 1; break;
    case 0x25: if (func_08821684() >= v) return 1; break;
    case 0x26: if (func_08821684() <= v) return 1; break;
    case 0x27: if (func_08821684() == v) return 1; break;
    case 0x28: if (func_088DBC54(0x1000, 0x10020) > v) return 1; break;
    case 0x29: if (func_088DBC54(0x1000, 0x10020) < v) return 1; break;
    case 0x2A: if (func_088DBC54(0x1000, 0x10020) >= v) return 1; break;
    case 0x2B: if (func_088DBC54(0x1000, 0x10020) <= v) return 1; break;
    case 0x2C: if (func_088DBC54(0x1000, 0x10020) == v) return 1; break;
    case 0x2D: if (Flag_Get(v)) return 1; break;
    case 0x2E: if (!Flag_Get(v)) return 1; break;
    case 0x2F: { Actor *t = Foe(s);
        if (!t) break;
        int c = func_08918F5C(func_089617B4(), &t->pos, &s->pos);
        if (c == -1 || c < 4) {
            V d; V u;
            Sub(u, t->pos, s->pos);
            d = u;
            if (Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) >= v) return 1;
        } else if (c * 4 >= v) return 1;
        break;
    }
    case 0x30: { Actor *t = Foe(s);
        if (!t) break;
        int c = func_08918F5C(func_089617B4(), &t->pos, &s->pos);
        if (c == -1 || c < 4) {
            V d; V u;
            Sub(u, t->pos, s->pos);
            d = u;
            if (Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) <= v) return 1;
        } else if (c * 4 <= v) return 1;
        break;
    }
    case 0x31: { Actor *t = Foe(s); if (!t) break; if (s->f3E0 - t->f3E0 > v) return 1; break; }
    case 0x32: { Actor *t = Foe(s); if (!t) break; if (s->f3E0 - t->f3E0 < v) return 1; break; }
    case 0x33: { Actor *t = Foe(s); if (!t) break; if (s->f3E0 - t->f3E0 >= v) return 1; break; }
    case 0x34: { Actor *t = Foe(s); if (!t) break; if (s->f3E0 - t->f3E0 <= v) return 1; break; }
    case 0x35: { Actor *t = Foe(s); if (!t) break; if (s->f3E0 - t->f3E0 == v) return 1; break; }
    case 0x36: { Actor *t = Foe(s); if (!t) break; if (s->f3E4 - t->f3E4 > v) return 1; break; }
    case 0x37: { Actor *t = Foe(s); if (!t) break; if (s->f3E4 - t->f3E4 < v) return 1; break; }
    case 0x38: { Actor *t = Foe(s); if (!t) break; if (s->f3E4 - t->f3E4 >= v) return 1; break; }
    case 0x39: { Actor *t = Foe(s); if (!t) break; if (s->f3E4 - t->f3E4 <= v) return 1; break; }
    case 0x3A: { Actor *t = Foe(s); if (!t) break; if (s->f3E4 - t->f3E4 == v) return 1; break; }
    case 0x3B: { float d; if (!func_08829A90(s, &d, -1, 0)) break; if (d >= v) return 1; break; }
    case 0x3C: { float d; if (!func_08829A90(s, &d, -1, 0)) break; if (d <= v) return 1; break; }
    case 0x3D: { float d; if (!func_088DBA64(&s->pos, 0x1000, 0x10020, &d)) break; if (d >= v) return 1; break; }
    case 0x3E: { float d; if (!func_088DBA64(&s->pos, 0x1000, 0x10020, &d)) break; if (d <= v) return 1; break; }
    case 0x3F: if (!s->fD8) return 1; break;
    case 0x43: if (s->f4C & v) return 1; break;
    case 0x44: { Actor *t = s->f934; if (!t) break; if (t->f4C & v) return 1; break; }
    case 0x45: if (s->f7C >= v) return 1; break;
    case 0x46: if (s->f7C <= v) return 1; break;
    case 0x47: { Actor *t = s->f930; if (!t) break; if (t->f4C & v) return 1; break; }
    case 0x48: if (s->f40 & v) return 1; break;
    case 0x49: if (!(s->f40 & v)) return 1; break;
    case 0x4A: if (!s->fDC) return 1; break;
    case 0x4B: if (s->f3C8 >= v) return 1; break;
    case 0x4C: if (s->f3C8 <= v) return 1; break;
    case 0x4D: if (s->f3C8 == v) return 1; break;
    case 0x4E: { Actor *t = Foe(s); if (!t) break; if (func_0882171C(t, 0)) return 1; break; }
    case 0x40: case 0x41: case 0x42: case 0x4F: return 0;
    case 0x50: break;
    case 0x51: if (func_08805944() == v) return 1; break;
    case 0x52: if (g_Save.f68 == v) return 1; break;
    case 0x53: if (func_088DBC54(0x1000, 0x1010020) == v) return 1; break;
    case 0x54: if (g_Save.f78 == v) return 1; break;
    case 0x55: {
        float d;
        Actor *t = func_08829A90(s, &d, 0, 0);
        if (!t || (t->f40 & 0x4000) || (t->f1C & 0x20)) break;
        if (d < 12.0f) {
            if (s->f4C & 0x40000) break;
            s->f4C |= 0x40000;
            return 1;
        }
        s->f4C &= ~0x40000;
        break;
    }
    case 0x56: { Actor *t = s->f930; if (!t) break; if (t->f14 == v) return 1; break; }
    case 0x57: if (s->f3EC == v) return 1; break;
    case 0x58: if (!func_088C119C()) return 1; break;
    case 0x59: if (s->f340 != v) return 1; break;
    case 0x5A: if (g_Save.f8 == v) return 1; break;
    case 0x5B: if (!s->f3D0) return 1; break;
    case 0x5C: if (!s->f3D4) return 1; break;
    case 0x5D: { float d; if (!func_08829A90(s, &d, -1, D_089AF430)) break; if (d <= v) return 1; break; }
    case 0x5E: {
        switch (g_Save.f24) {
        case 17: if (Flag_Get(0x8B5)) return v; break;
        case 18: if (Flag_Get(0x8BD)) return v; break;
        case 19: if (Flag_Get(0x8C5)) return v; break;
        }
        return v ^ 1;
    }
    case 0x5F: break;
    case 0x60: if (g_GameState.f1C != v) return 1; break;
    case 0x61: if (func_0896AF14(g_GameState.f1C) == func_0896AF14(v)) return 1; break;
    case 0x62: if (func_089682E8() & v) return 1; break;
    case 0x63: if (!(func_089682E8() & v)) return 1; break;
    case 0x64: { Actor *t = Foe(s); if (!t) break; if (t->f4C & v) return 1; break; }
    case 0x65: if (!func_0881B9B0(s)) { s->f340 = 2; break; } return 1;
    case 0x66: if (Var_Get(0) != v) { s->f340 = 2; break; } return 1;
    case 0x67: if (func_0896B6E4()) return 1; break;
    case 0x68: if (func_0896B8A0()) return 1; break;
    case 0x69: if (Flag_Get(v)) return 1; break;
    case 0x6A: if (!Flag_Get(v)) return 1; break;
    case 0x6B: if (Var_Get(0) >= v) return 1; break;
    case 0x6C: if (Var_Get(0) <= v) return 1; break;
    case 0x6D: { Actor *t = Actor_FindByName(D_089AF438);
        if (!t) break; if ((t->f40 & 0x4000) || (t->f1C & 0x20)) break;
        int c = func_08918F5C(func_089617B4(), &t->pos, &s->pos);
        if (c == -1 || c < 4) {
            V d; V u;
            Sub(u, t->pos, s->pos);
            d = u;
            if (Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) <= v) return 1;
        } else if (c * 4 <= v) return 1;
        break;
    }
    case 0x6E: { Fld *t = Field_Get(); if (!t) break; if (t->f74 == v) return 1; break; }
    case 0x6F: if (s->f8DC && s->f2C == v && !(*s->f8DC & 2)) return 1; break;
    case 0x70: if (Var_Get(0x64) == v) return 1; break;
    case 0x71: if (g_GameState.f1C == v) return 1; break;
    case 0x72: if (!Flag_Get(0x11DA)) break; Flag_Set(0x11DA, 0); func_089682AC(0x1000000); return 1;
    }
    return 0;
}
