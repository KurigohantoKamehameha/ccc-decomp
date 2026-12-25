#include "game/skill_motion_funcs.h"

extern "C" {
int SkillMotion_ToAction(int id)
{
    int result = -1;
    switch (id) {
    case 1300:
        result = 20;
        break;
    case 1310:
        result = 21;
        break;
    case 1320:
        result = 22;
        break;
    case 1330:
        result = 23;
        break;
    case 1400:
        result = 24;
        break;
    case 1410:
        result = 25;
        break;
    case 1420:
        result = 26;
        break;
    case 1430:
        result = 27;
        break;
    case 1440:
        result = 28;
        break;
    case 1450:
        result = 29;
        break;
    case 1600:
    case 1601:
        result = 31;
        break;
    }
    return result;
}
}
