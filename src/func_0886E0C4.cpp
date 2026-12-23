extern "C" { struct Unit; struct Battle; void Flag_Split(unsigned int, int *, int *); int Chara_GetKind(void *); void func_0886C598(Unit *); Battle *Battle_Get(void); void func_0884E00C(Battle *, int); int rand(void); void func_08843434(Unit *, int); int func_08821F2C(int); void func_08842C6C(Unit *, int, int, int, int, int); void func_08826D0C(void *, int); }
struct Side { char p0[0x3C]; unsigned char f3C[6]; char p42[0xCA]; };
struct Battle { char p0[0x104]; Side side[2]; };
struct Group { unsigned int flags[3]; };
inline bool HasAt(Group *g, int j) { int w, k; Flag_Split(j, &w, &k); return (g->flags[w] & (1 << k)) != 0; }
struct Unit { void *f0; char p4[0x10]; int side; int f18; char p1C[0x124]; int f140, f144, f148, f14C, f150, f154; unsigned int f158; int f15C[4], f16C[4]; int f17C; Group groups[7]; int a1D4[7][35], a5A8[7][35], a97C[7][35], aD50[7][35];
    void Clear(int i, int j) { int w, k; Flag_Split(j, &w, &k); groups[i].flags[w] &= ~(1 << k); aD50[i][j] = 0; a97C[i][j] = 0; a5A8[i][j] = 0; a1D4[i][j] = 0; }
    void Wipe(int i) { for (int n = 0; n < 3; n++) groups[i].flags[n] = 0; }
    void Set(int i, int j, int a, int b, int c, int d) { int w, k; if (i != 0 && i != 5) Wipe(i); Flag_Split(j, &w, &k); groups[i].flags[w] |= 1 << k; a1D4[i][j] = a; a5A8[i][j] = b; a97C[i][j] = c; aD50[i][j] = d; }
    void Buff(int bit, int b, int c, int d, int e) { int keep = f150; func_0886C598(this); f150 = keep; f140 |= bit; f144 = b; f148 = c; f14C = d; f154 = e; }
    void Part(int i, int b, int c) { f158 |= 1 << i; f15C[i] = b; f16C[i] = c; }
};
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short Next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
extern "C" bool func_0886E0C4(Unit *s, int op, int a, int slot, int b, int c, int d, int e)
{
    if (op <= 0 && op >= 0x3A) return false;
    if (!Chara_GetKind(s->f0)) return false;
    switch (op) {
    case 0x34: s->Buff(0x40, b, c, d, e); if (s->side == 0) { Battle *t = Battle_Get(); if (t) func_0884E00C(t, d); } break;
    case 0x1: s->Buff(1, b, c, d, e); break;
    case 0x2: s->Buff(2, b, c, d, e); break;
    case 0x2F: s->Buff(32, b, c, d, e); break;
    case 0x3: s->Buff(4, b, c, d, e); break;
    case 0x4: s->Buff(8, b, c, d, e); if (s->side == 0 || s->side == 1) { Battle *t = Battle_Get(); if (t) { int n = s->side; Rng r; for (int i = 0; i < 6; i++) t->side[n].f3C[i] = r.Next() % 100 <= d; } } break;
    case 0x2E: s->Buff(0x10, b, c, d, e); break;
    case 0x5: s->Part(0, b, c); break;
    case 0x6: s->Part(1, b, c); break;
    case 0x7: s->Part(2, b, c); break;
    case 0x8: s->Part(3, b, c); break;
    case 0x9: { s->f17C = c; func_08843434(s, 4); int k = 0x206A000; if (func_08821F2C(s->f18) == 0x61) k = 0x206A00A; func_08842C6C(s, k, 0, -1, 1, 4); } break;
    case 0xA: func_08826D0C(s->f0, 0); break;
    case 0xB: if (slot == 0 && HasAt(s->groups, 5)) s->Clear(0, 5); else s->Set(slot, 0, a, b, c, d); break;
    case 0xC: if (slot == 0 && HasAt(s->groups, 5)) s->Clear(0, 5); else s->Set(slot, 1, a, b, c, d); break;
    case 0xD: if (slot == 0 && HasAt(s->groups, 6)) s->Clear(0, 6); else s->Set(slot, 2, a, b, c, d); break;
    case 0xE: if (slot == 0 && HasAt(s->groups, 7)) s->Clear(0, 7); else s->Set(slot, 3, a, b, c, d); break;
    case 0xF: if (slot == 0 && HasAt(s->groups, 8)) s->Clear(0, 8); else s->Set(slot, 4, a, b, c, d); break;
    case 0x14: s->Set(slot, 9, a, b, c, d); break;
    case 0x15: if (slot == 0 && HasAt(s->groups, 11)) s->Clear(0, 11); else s->Set(slot, 10, a, b, c, d); break;
    case 0x17: s->Set(slot, 12, a, b, c, d); break;
    case 0x18: s->Set(slot, 13, a, b, c, d); break;
    case 0x19: s->Set(slot, 14, a, b, c, d); break;
    case 0x1A: s->Set(slot, 15, a, b, c, d); break;
    case 0x1B: s->Set(slot, 16, a, b, c, d); break;
    case 0x27: s->Set(slot, 17, a, b, c, d); break;
    case 0x1C: if (slot == 0 && HasAt(s->groups, 5)) s->Clear(0, 5); else s->Set(slot, 0, a, b, c, d); if (slot == 0 && HasAt(s->groups, 6)) s->Clear(0, 6); else s->Set(slot, 2, a, b, c, d); s->Set(slot, 20, a, b, c, d); break;
    case 0x1D: s->Set(slot, 19, a, b, c, d); break;
    case 0x1E: s->Set(slot, 20, a, b, c, d); break;
    case 0x1F: s->Set(slot, 21, a, b, c, d); break;
    case 0x20: s->Set(slot, 22, a, b, c, d); break;
    case 0x21: s->Set(slot, 23, a, b, c, d); break;
    case 0x22: s->Set(slot, 24, a, b, c, d); break;
    case 0x23: s->Set(slot, 25, a, b, c, d); break;
    case 0x24: s->Set(slot, 26, a, b, c, d); break;
    case 0x25: s->Set(slot, 27, a, b, c, d); break;
    case 0x26: s->Set(slot, 28, a, b, c, d); break;
    case 0x31: s->Set(slot, 30, a, b, c, d); break;
    case 0x33: s->Set(slot, 31, a, b, c, d); break;
    case 0x35: s->Set(slot, 32, a, b, c, d); break;
    case 0x38: s->Set(slot, 33, a, b, c, d); break;
    case 0x32: s->Set(slot, 34, a, b, c, d); break;
    case 0x10: if (slot == 0 && HasAt(s->groups, 0)) s->Clear(0, 0); else if (slot == 0 && HasAt(s->groups, 1)) s->Clear(0, 1); else s->Set(slot, 5, a, b, c, d); break;
    case 0x11: if (slot == 0 && HasAt(s->groups, 2)) s->Clear(0, 2); else s->Set(slot, 6, a, b, c, d); break;
    case 0x12: if (slot == 0 && HasAt(s->groups, 3)) s->Clear(0, 3); else s->Set(slot, 7, a, b, c, d); break;
    case 0x13: if (slot == 0 && HasAt(s->groups, 4)) s->Clear(0, 4); else s->Set(slot, 8, a, b, c, d); break;
    case 0x16: if (slot == 0 && HasAt(s->groups, 10)) s->Clear(0, 10); else s->Set(slot, 11, a, b, c, d); break;
    }
    return true;
}
