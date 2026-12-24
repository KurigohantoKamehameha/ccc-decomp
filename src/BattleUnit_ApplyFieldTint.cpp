#include "game/actor.h"
#include "game/battle_unit.h"
union Cu { struct { unsigned char r, g, b, a; } c; int v; };
struct Tint { int f0; int color; };
struct Model { int flags; char q[0x1DC]; int color; void Set(int c) { flags |= 0x80; color = c; }
 void Bl(int tc) { float n = 0.15f; int mc = color;  Cu q; q.c.r = (int)((mc & 0xFFu) + (int)((tc & 0xFF) - (mc & 0xFFu)) * n); q.c.g = (int)(((mc >> 8) & 0xFFu) + (int)(((tc >> 8) & 0xFF) - ((mc >> 8) & 0xFFu)) * n); q.c.b = (int)(((mc >> 16) & 0xFFu) + (int)(((tc >> 16) & 0xFF) - ((mc >> 16) & 0xFFu)) * n); q.c.a = 0xFF; Set(q.v); } void Bt(const Tint *t) { float n = 0.15f; int mc = color; int tc = t->color;  Cu q; q.c.r = (int)((mc & 0xFFu) + (int)((tc & 0xFF) - (mc & 0xFFu)) * n); q.c.g = (int)(((mc >> 8) & 0xFFu) + (int)(((tc >> 8) & 0xFF) - ((mc >> 8) & 0xFFu)) * n); q.c.b = (int)(((mc >> 16) & 0xFFu) + (int)(((tc >> 16) & 0xFF) - ((mc >> 16) & 0xFFu)) * n); q.c.a = 0xFF; Set(q.v); } void Br(const int &tc) { float n = 0.15f; int mc = color;  Cu q; q.c.r = (int)((mc & 0xFFu) + (int)((tc & 0xFF) - (mc & 0xFFu)) * n); q.c.g = (int)(((mc >> 8) & 0xFFu) + (int)(((tc >> 8) & 0xFF) - ((mc >> 8) & 0xFFu)) * n); q.c.b = (int)(((mc >> 16) & 0xFFu) + (int)(((tc >> 16) & 0xFF) - ((mc >> 16) & 0xFFu)) * n); q.c.a = 0xFF; Set(q.v); } void Bk(int tc, float n) { int mc = color;  Cu q; q.c.r = (int)((mc & 0xFFu) + (int)((tc & 0xFF) - (mc & 0xFFu)) * n); q.c.g = (int)(((mc >> 8) & 0xFFu) + (int)(((tc >> 8) & 0xFF) - ((mc >> 8) & 0xFFu)) * n); q.c.b = (int)(((mc >> 16) & 0xFFu) + (int)(((tc >> 16) & 0xFF) - ((mc >> 16) & 0xFFu)) * n); q.c.a = 0xFF; Set(q.v); } };

struct Link { char p[0x10]; Tint tint; };

extern "C" void BattleUnit_ApplyFieldTint(BattleUnit *unit)
{
    if (unit->actor && unit->fieldLink) {
        Tint *t = &((Link *)unit->fieldLink)->tint;
        if (t) { int c = t->color; ((Model *)((char *)&unit->actor->resource))->Bl(c); }
    }
}
