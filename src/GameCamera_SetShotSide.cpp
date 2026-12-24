extern "C" {
#include "game/battle.h"
#include "game/game_camera.h"
}

struct __attribute__((aligned(16))) Position {
    float x, y, z;
    Position() {}
    Position(const Position &p) : x(p.x), y(p.y), z(p.z) {}
};

struct Fighter {
    char pad00[4];
    Fighter *opponent;
    char pad08[0x28];
    Position position;
};



extern "C" void Vfpu_Vec3Sub(Position *, const Position *, const Position *);

extern "C" void GameCamera_SetShotSide(GameCamera *view, int side)
{
    Battle *battle = Battle_Get();
    if (!battle) return;
    Fighter *fighter = (Fighter *)battle->shotUnit;
    Fighter *opponent = fighter->opponent;
    Position first(fighter->position);
    Position second(opponent->position);
    Position forward, backward, delta, reverse;
    switch (side) {
    case 0:
        Vfpu_Vec3Sub(&delta, &first, &second);
        forward.x = delta.x;
        forward.y = delta.y;
        forward.z = delta.z;
        (*(Position *)&view->shotForward) = forward;
        break;
    case 1:
        Vfpu_Vec3Sub(&reverse, &second, &first);
        backward.x = reverse.x;
        backward.y = reverse.y;
        backward.z = reverse.z;
        (*(Position *)&view->shotForward) = backward;
        break;
    }
}
