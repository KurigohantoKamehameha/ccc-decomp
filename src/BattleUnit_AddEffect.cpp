#include "game/battle.h"

extern "C" { struct BattleUnitView; struct Battle; void Flag_Split(unsigned int, int *, int *); int Chara_GetKind(Actor *); void BattleUnit_ClearAilment(BattleUnitView *); void Battle_RollExtraSkills(Battle *, int); int rand(void); void BattleUnit_DeleteEffects(BattleUnitView *, int); int CharaId_GetBase(int); void BattleUnit_CreateEffect(BattleUnitView *, int, int, int, int, int); void Chara_SetHp(void *, int); }

inline bool HasAt(EffectGroup *g, int j) { int w, k; Flag_Split(j, &w, &k); return (g->flags[w] & (1 << k)) != 0; }
struct BattleUnitView : BattleUnit {
    void Clear(int i, int j) { int w, k; Flag_Split(j, &w, &k); effects[i].flags[w] &= ~(1 << k); effectTurns[i][j] = 0; effectAmounts[i][j] = 0; effectTypes[i][j] = 0; effectIds[i][j] = 0; }
    void Wipe(int i) { for (int n = 0; n < 3; n++) effects[i].flags[n] = 0; }
    void Set(int i, int j, int a, int b, int c, int d) { int w, k; if (i != 0 && i != 5) Wipe(i); Flag_Split(j, &w, &k); effects[i].flags[w] |= 1 << k; effectIds[i][j] = a; effectTypes[i][j] = b; effectAmounts[i][j] = c; effectTurns[i][j] = d; }
    void Buff(int bit, int b, int c, int d, int e) { int keep = ailmentStacks; BattleUnit_ClearAilment(this); ailmentStacks = keep; ailmentFlags |= bit; ailmentKind = b; ailmentTurns = c; ailmentValue = d; ailmentSource = e; }
    void Part(int i, int b, int c) { statusMask |= 1 << i; statusTypes[i] = b; statusValues[i] = c; }
};
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short Next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
extern "C" bool BattleUnit_AddEffect(BattleUnitView *s, int op, int a, int slot, int b, int c, int d, int e)
{
    if (op <= 0 && op >= 0x3A) return false;
    if (!Chara_GetKind(s->actor)) return false;
    switch (op) {
    case 0x34: s->Buff(0x40, b, c, d, e); if (s->side == 0) { Battle *t = Battle_Get(); if (t) Battle_RollExtraSkills(t, d); } break;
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
    case 0x9: { s->f17C = c; BattleUnit_DeleteEffects(s, 4); int k = 0x206A000; if (CharaId_GetBase(s->kind) == 0x61) k = 0x206A00A; BattleUnit_CreateEffect(s, k, 0, -1, 1, 4); } break;
    case 0xA: Chara_SetHp(s->actor, 0); break;
    case 0xB: if (slot == 0 && HasAt(s->effects, 5)) s->Clear(0, 5); else s->Set(slot, 0, a, b, c, d); break;
    case 0xC: if (slot == 0 && HasAt(s->effects, 5)) s->Clear(0, 5); else s->Set(slot, 1, a, b, c, d); break;
    case 0xD: if (slot == 0 && HasAt(s->effects, 6)) s->Clear(0, 6); else s->Set(slot, 2, a, b, c, d); break;
    case 0xE: if (slot == 0 && HasAt(s->effects, 7)) s->Clear(0, 7); else s->Set(slot, 3, a, b, c, d); break;
    case 0xF: if (slot == 0 && HasAt(s->effects, 8)) s->Clear(0, 8); else s->Set(slot, 4, a, b, c, d); break;
    case 0x14: s->Set(slot, 9, a, b, c, d); break;
    case 0x15: if (slot == 0 && HasAt(s->effects, 11)) s->Clear(0, 11); else s->Set(slot, 10, a, b, c, d); break;
    case 0x17: s->Set(slot, 12, a, b, c, d); break;
    case 0x18: s->Set(slot, 13, a, b, c, d); break;
    case 0x19: s->Set(slot, 14, a, b, c, d); break;
    case 0x1A: s->Set(slot, 15, a, b, c, d); break;
    case 0x1B: s->Set(slot, 16, a, b, c, d); break;
    case 0x27: s->Set(slot, 17, a, b, c, d); break;
    case 0x1C: if (slot == 0 && HasAt(s->effects, 5)) s->Clear(0, 5); else s->Set(slot, 0, a, b, c, d); if (slot == 0 && HasAt(s->effects, 6)) s->Clear(0, 6); else s->Set(slot, 2, a, b, c, d); s->Set(slot, 20, a, b, c, d); break;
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
    case 0x10: if (slot == 0 && HasAt(s->effects, 0)) s->Clear(0, 0); else if (slot == 0 && HasAt(s->effects, 1)) s->Clear(0, 1); else s->Set(slot, 5, a, b, c, d); break;
    case 0x11: if (slot == 0 && HasAt(s->effects, 2)) s->Clear(0, 2); else s->Set(slot, 6, a, b, c, d); break;
    case 0x12: if (slot == 0 && HasAt(s->effects, 3)) s->Clear(0, 3); else s->Set(slot, 7, a, b, c, d); break;
    case 0x13: if (slot == 0 && HasAt(s->effects, 4)) s->Clear(0, 4); else s->Set(slot, 8, a, b, c, d); break;
    case 0x16: if (slot == 0 && HasAt(s->effects, 10)) s->Clear(0, 10); else s->Set(slot, 11, a, b, c, d); break;
    }
    return true;
}
