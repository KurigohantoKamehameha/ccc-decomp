#include "game/battle.h"

typedef struct Participant {
    char pad00[4];
    struct Participant *opponent;
    struct Participant *partner;
    struct Participant *fallback;
    char pad10[4];
    int id;
} Participant;

extern void func_0882FE64(void *, int, int, int, float, float, float);

void func_0882F6FC(void *context, int target, int mode, float x, float y, float z)
{
    Battle *battle = Battle_Get();
    if (!battle) return;
    Participant *first = (Participant *)battle->f370;
    Participant *second = first->opponent;
    Participant *left = first->partner ? first->partner : first->fallback;
    Participant *right = second->partner ? second->partner : second->fallback;
    int firstId = first->id;
    int secondId = second->id;
    int leftValue = -1;
    if (left) leftValue = left->id;
    unsigned int leftId = leftValue;
    int rightValue = -1;
    if (right) rightValue = right->id;
    unsigned int rightId = rightValue;

    switch (target) {
    case 0:
        func_0882FE64(context, firstId, 0, mode, x, y, z);
        break;
    case 1:
        func_0882FE64(context, firstId, 1, mode, x, y, z);
        break;
    case 2:
        func_0882FE64(context, firstId, 2, mode, x, y, z);
        break;
    case 3:
        func_0882FE64(context, secondId, 0, mode, x, y, z);
        break;
    case 4:
        func_0882FE64(context, secondId, 1, mode, x, y, z);
        break;
    case 5:
        func_0882FE64(context, secondId, 2, mode, x, y, z);
        break;
    case 6:
        if (leftValue != -1) func_0882FE64(context, leftId, 0, mode, x, y, z);
        break;
    case 7:
        if (leftValue != -1) func_0882FE64(context, leftId, 1, mode, x, y, z);
        break;
    case 8:
        if (leftValue != -1) func_0882FE64(context, leftId, 2, mode, x, y, z);
        break;
    case 9:
        if (rightValue != -1) func_0882FE64(context, rightId, 0, mode, x, y, z);
        break;
    case 10:
        if (rightValue != -1) func_0882FE64(context, rightId, 1, mode, x, y, z);
        break;
    case 11:
        if (rightValue != -1) func_0882FE64(context, rightId, 2, mode, x, y, z);
        break;
    }
}
