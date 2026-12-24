#include "game/vec_copy.h"
extern "C" {
#include "game/battle.h"
#include "game/game_camera.h"
}

struct Fighter {
    char pad00[4];
    Fighter *opponent;
    char pad08[0x28];
    Pos3 position;
};

extern "C" void Vfpu_Vec3Sub(Pos3 *, const Pos3 *, const Pos3 *);

extern "C" void GameCamera_SetShotSide(GameCamera *view, int side)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return;
    Fighter *fighter = (Fighter *)battle->shotUnit;
    Fighter *opponent = fighter->opponent;
    Pos3 first(fighter->position);
    Pos3 second(opponent->position);
    Pos3 forward, backward, delta, reverse;
    switch (side) {
    case 0:
        Vfpu_Vec3Sub(&delta, &first, &second);
        forward.x = delta.x;
        forward.y = delta.y;
        forward.z = delta.z;
        (*(Pos3 *)&view->shotForward) = forward;
        break;
    case 1:
        Vfpu_Vec3Sub(&reverse, &second, &first);
        backward.x = reverse.x;
        backward.y = reverse.y;
        backward.z = reverse.z;
        (*(Pos3 *)&view->shotForward) = backward;
        break;
    }
}
