extern "C" {
struct Unit { int f0; Unit *f4, *f8, *fC; int f10, index, f18, f1C, team; };
struct Battle { char p[0xF4]; Unit *units[4]; Unit *Get(int i) { if (i < 0 || i >= 4) return 0; return units[i]; } };
Battle *Battle_Get(void);
inline Unit *At(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline Unit *V(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return *u; }
void func_088666F0(Unit *unit, int kind, Unit **out)
{
    switch (kind) {
    case 0: *out = unit; break;
    case 1: { Unit *u = unit->f4; if (u) *out = u; break; }
    case 2: { if (unit->f8) *out = unit->f8; else { Unit *u = unit->fC; if (u) *out = u; } break; }
    case 3: { Battle *b = Battle_Get(); if (b) { int i = 0; int n = 0; Unit **p = out; out = b->units; for (; i < 4; i++, out++) { Unit *u = V(out, i); if (u && i != unit->index) { p[n] = u; n++; } } } break; }
    case 4: { Battle *b = Battle_Get(); if (b) { int i = 0; int n = 0; Unit **p = out; out = b->units; for (; i < 4; i++, out++) { Unit *u = V(out, i); if (u && u->team == 2) { p[n] = u; n++; } } } break; }
    case 5: { Battle *b = Battle_Get(); if (b) { for (int i = 0; i < 4; i++) { Unit *u = At(b->units, i); if (u && (u->team == 1 || u->team == 3)) { *out = u; out++; } } } break; }
    }
}
}
