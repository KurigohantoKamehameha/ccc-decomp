#include "game/actor.h"
#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"

struct Tint {
    int f0;
    int color;
};

struct FieldLink {
    char pad0[0x10];
    Tint tint;
};

struct TintedModel : Model {
    void SetColor(int value)
    {
        flags |= 0x80;
        color = value;
    }

    void Blend(int target)
    {
        float rate = 0.15f;
        int from = color;
        ActorColor mixed;
        mixed.c.r = (int)((from & 0xFFu) + (int)((target & 0xFF) - (from & 0xFFu)) * rate);
        mixed.c.g = (int)(((from >> 8) & 0xFFu) + (int)(((target >> 8) & 0xFF) - ((from >> 8) & 0xFFu)) * rate);
        mixed.c.b = (int)(((from >> 16) & 0xFFu) + (int)(((target >> 16) & 0xFF) - ((from >> 16) & 0xFFu)) * rate);
        mixed.c.a = 0xFF;
        SetColor(mixed.v);
    }
};

void BattleUnit_ApplyFieldTint(BattleUnit *unit)
{
    if (unit->actor && unit->fieldLink) {
        Tint *tint = &((FieldLink *)unit->fieldLink)->tint;
        if (tint) {
            int color = tint->color;
            ((TintedModel *)&unit->actor->model)->Blend(color);
        }
    }
}
