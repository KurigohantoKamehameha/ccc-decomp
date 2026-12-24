#include "game/funcs.h"
#include "game/protos.h"
#include "game/skill_icon.h"

#ifdef __cplusplus
extern "C" {
#endif
void SkillIcon_PlayOut(SkillIcon *icon)
{
    int temp_a1;

    temp_a1 = icon->layout.motion;
    if ((temp_a1 == 9) || (temp_a1 == 0xB)) {
        Layout_PlayMotion(((void *)((char *)&icon->layout)), 0xA, 1, 0);
    }
}

#ifdef __cplusplus
}
#endif
