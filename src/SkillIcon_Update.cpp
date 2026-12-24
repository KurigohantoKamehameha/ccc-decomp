#include "game/layout.h"
#include "game/skill_icon.h"
#include "game/field_funcs.h"
#include "game/layout_funcs.h"
#include "game/skill_icon_funcs.h"
extern "C" {
void SkillIcon_Update(SkillIcon *icon)
{
    unsigned int temp_a0;
    int temp_v0;
    Layout *temp_s1;
    SkillIcon_CallState((void *)((char *)&icon->state), icon);
    temp_s1 = (Layout *)((char *)&icon->layout);
    if (Layout_IsMotionStopAt(temp_s1, 9) != 0) {
        Layout_TryPlayMotion(temp_s1, 0xB, 0, 0);
    }
    temp_v0 = Field_Get();
    if (temp_v0 != 0) {
        if ((*((unsigned char *)(((signed char *)temp_v0) + 0x1F1))) != 0) {
            SkillIcon_FieldShow(icon);
        } else {
            SkillIcon_FieldHide(icon);
        }
    }
    temp_a0 = icon->flags;
    if ((temp_a0 & 0x20) || (temp_a0 & 8)) {
        SkillIcon_PlayIn(icon);
    } else if ((temp_a0 & 0x10) || (temp_a0 & 0x40)) {
        SkillIcon_PlayOut(icon);
    }
    Layout_Update(temp_s1);
}
}
