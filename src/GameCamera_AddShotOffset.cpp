#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/game_camera_funcs.h"

extern "C" {
typedef struct Participant {
    char pad00[4];
    struct Participant *opponent;
    struct Participant *partner;
    struct Participant *fallback;
    char pad10[4];
    int id;
} Participant;

void GameCamera_AddShotOffset(GameCamera *context, int target, Vec3W *mode, float x, float y, float z)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return;
    Participant *first = (Participant *)battle->shotUnit;
    Participant *second = first->opponent;
    Participant *left = first->partner ? first->partner : first->fallback;
    Participant *right = second->partner ? second->partner : second->fallback;
    int firstId = first->id;
    int secondId = second->id;
    int leftValue = -1;
    if (left)
        leftValue = left->id;
    unsigned int leftId = leftValue;
    int rightValue = -1;
    if (right)
        rightValue = right->id;
    unsigned int rightId = rightValue;

    switch (target) {
    case 0:
        GameCamera_GetUnitPoint(context, firstId, 0, (Vec3A *)mode, x, y, z);
        break;
    case 1:
        GameCamera_GetUnitPoint(context, firstId, 1, (Vec3A *)mode, x, y, z);
        break;
    case 2:
        GameCamera_GetUnitPoint(context, firstId, 2, (Vec3A *)mode, x, y, z);
        break;
    case 3:
        GameCamera_GetUnitPoint(context, secondId, 0, (Vec3A *)mode, x, y, z);
        break;
    case 4:
        GameCamera_GetUnitPoint(context, secondId, 1, (Vec3A *)mode, x, y, z);
        break;
    case 5:
        GameCamera_GetUnitPoint(context, secondId, 2, (Vec3A *)mode, x, y, z);
        break;
    case 6:
        if (leftValue != -1)
            GameCamera_GetUnitPoint(context, leftId, 0, (Vec3A *)mode, x, y, z);
        break;
    case 7:
        if (leftValue != -1)
            GameCamera_GetUnitPoint(context, leftId, 1, (Vec3A *)mode, x, y, z);
        break;
    case 8:
        if (leftValue != -1)
            GameCamera_GetUnitPoint(context, leftId, 2, (Vec3A *)mode, x, y, z);
        break;
    case 9:
        if (rightValue != -1)
            GameCamera_GetUnitPoint(context, rightId, 0, (Vec3A *)mode, x, y, z);
        break;
    case 10:
        if (rightValue != -1)
            GameCamera_GetUnitPoint(context, rightId, 1, (Vec3A *)mode, x, y, z);
        break;
    case 11:
        if (rightValue != -1)
            GameCamera_GetUnitPoint(context, rightId, 2, (Vec3A *)mode, x, y, z);
        break;
    }
}
}
