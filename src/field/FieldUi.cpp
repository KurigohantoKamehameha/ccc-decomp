#include "game/bg_field_funcs.h"
#include "game/dungeon_hud_funcs.h"
#include "game/field_ui_funcs.h"
#include "game/time_icon_funcs.h"

void FieldUi_Show(void)
{
    int temp_s0;
    int temp_v0;

    temp_v0 = BgField_Get();
    if (temp_v0 != 0) {
        temp_s0 = TimeIcon_Get();
        if (BgField_IsDungeon((BgField *)temp_v0) != 0) {
            DungeonHud_Show();
            DungeonHud_PlayMotion2();
            if (temp_s0 != 0) {
                TimeIcon_Hide((TimeIcon *)temp_s0);
            }
        } else {
            DungeonHud_Hide();
            if (temp_s0 != 0) {
                TimeIcon_Show(temp_s0);
            }
        }
    }
}

void FieldUi_Enable(void)
{
    void *bg = (void *)BgField_Get();
    if (bg) {
        if (BgField_IsDungeon((BgField *)bg)) {
            DungeonHud_Enable();
        } else {
            void *x = (void *)TimeIcon_Get();
            if (x)
                TimeIcon_Show((int)x);
        }
    }
}

void FieldUi_Disable(unsigned char flag)
{
    void *bg = (void *)BgField_Get();
    if (bg) {
        if (BgField_IsDungeon((BgField *)bg)) {
            DungeonHud_Disable();
        } else {
            void *x = (void *)TimeIcon_Get();
            if (x) {
                if (flag)
                    TimeIcon_HideNow((int)x);
                else
                    TimeIcon_Hide((TimeIcon *)x);
            }
        }
    }
}
