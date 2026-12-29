extern "C" {
#include "game/battle_movement.h"
#include "game/unit_pattern_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/battle.h"
#include "game/vec.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"
struct HudMarker;

struct Marker {
    int f0, index, kind, x, y;
    int data[3];
};

void BattleHud_GetMarkerPos(Vec2A *out, HudMarker *context, Marker marker)
{
    Vec3A pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    Vec3A *position = &pos;
    Battle *battle = Battle_Get();
    if (battle) {
        BattleUnit *unit = Battle_UnitAt(battle->units, marker.index);
        if (unit)
            BattleHud_ProjectBone((int)context, unit, marker.kind, marker.x, marker.y, (Vec3W *)position);
    }
    int x = (int)pos.x;
    int y = (int)pos.y;
    BattleHud_ClampPos(&x, &y);
    Vec2A point;
    point.x = (float)x;
    point.y = (float)y;
    *out = point;
}
}
