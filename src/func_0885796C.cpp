extern "C" {
#include "game/battle.h"

struct Marker {
    int f0, index, kind, x, y;
    int data[3];
};

struct __attribute__((aligned(16))) Position {
    float x, y, z;
};

struct __attribute__((aligned(16))) ScreenPoint {
    float x, y;
};

void func_08857884(void *, BattleUnit *, int, int, int, Position *);
void func_08856064(int *, int *);

void func_0885796C(ScreenPoint *out, void *context, Marker marker)
{
    Position pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    Position *position = &pos;
    Battle *battle = Battle_Get();
    if (battle) {
        BattleUnit *unit = Battle_UnitAt(battle->units, marker.index);
        if (unit) func_08857884(context, unit, marker.kind, marker.x, marker.y, position);
    }
    int x = (int)pos.x;
    int y = (int)pos.y;
    func_08856064(&x, &y);
    ScreenPoint point;
    point.x = (float)x;
    point.y = (float)y;
    *out = point;
}
}
