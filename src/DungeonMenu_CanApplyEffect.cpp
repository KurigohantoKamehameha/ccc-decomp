#include "game/actor_funcs.h"
struct DungeonMenu;

extern "C" {
extern int Chara_GetHp(Actor *);
extern int Chara_GetMaxHp(Actor *);
extern int Chara_GetMp(Actor *);
extern int Chara_GetMaxMp(Actor *);

int DungeonMenu_CanApplyEffect(DungeonMenu *context, int mode, int target)
{
    int missing = 0;
    Actor *actors[2] = {0, 0};
    Actor *first = Actor_FindByKind(0);
    int res = 1;
    Actor *second = Actor_FindByKind(1);
    int i, stop = 0;
    switch (mode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
        switch (target) {
        case 0:
            actors[0] = first;
            break;
        case 2:
            actors[0] = first;
            actors[1] = second;
            break;
        case 1:
            actors[0] = second;
            break;
        }
        break;
    case 6:
        return res;
    default:
        return res;
    }

    for (i = 0; i < 2; i++) {
        if (!actors[i])
            continue;
        switch (mode) {
        case 0:
        case 1:
        case 7:
            if (Chara_GetHp(actors[i]) < Chara_GetMaxHp(actors[i]))
                missing++;
            break;
        case 2:
        case 3:
            if (Chara_GetMp(actors[i]) < Chara_GetMaxMp(actors[i]))
                missing++;
            break;
        case 4:
        case 5:
        case 8:
            if (Chara_GetHp(actors[i]) < Chara_GetMaxHp(actors[i]))
                missing++;
            if (Chara_GetMp(actors[i]) < Chara_GetMaxMp(actors[i]))
                missing++;
            break;
        }
    }
    if (missing) {
        return res;
    }
    return 0;
end:
    return res;
}
}
