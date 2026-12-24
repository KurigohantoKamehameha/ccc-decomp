#include "game/battle.h"
struct GameCamera;

extern "C" {
typedef struct Participant {
    char pad00[4];
    struct Participant *opponent;
    struct Participant *partner;
    struct Participant *fallback;
    char pad10[4];
    int id;
} Participant;

extern void GameCamera_GetUnitPoint(void *, int, int, int, float, float, float);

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
        GameCamera_GetUnitPoint(context, firstId, 0, (int)mode, x, y, z);
        break;
    case 1:
        GameCamera_GetUnitPoint(context, firstId, 1, (int)mode, x, y, z);
        break;
    case 2:
        GameCamera_GetUnitPoint(context, firstId, 2, (int)mode, x, y, z);
        break;
    case 3:
        GameCamera_GetUnitPoint(context, secondId, 0, (int)mode, x, y, z);
        break;
    case 4:
        GameCamera_GetUnitPoint(context, secondId, 1, (int)mode, x, y, z);
        break;
    case 5:
        GameCamera_GetUnitPoint(context, secondId, 2, (int)mode, x, y, z);
        break;
    case 6:
        if (leftValue != -1)
            GameCamera_GetUnitPoint(context, leftId, 0, (int)mode, x, y, z);
        break;
    case 7:
        if (leftValue != -1)
            GameCamera_GetUnitPoint(context, leftId, 1, (int)mode, x, y, z);
        break;
    case 8:
        if (leftValue != -1)
            GameCamera_GetUnitPoint(context, leftId, 2, (int)mode, x, y, z);
        break;
    case 9:
        if (rightValue != -1)
            GameCamera_GetUnitPoint(context, rightId, 0, (int)mode, x, y, z);
        break;
    case 10:
        if (rightValue != -1)
            GameCamera_GetUnitPoint(context, rightId, 1, (int)mode, x, y, z);
        break;
    case 11:
        if (rightValue != -1)
            GameCamera_GetUnitPoint(context, rightId, 2, (int)mode, x, y, z);
        break;
    }
}
}
