#include "game/addr.h"
#include "game/bg_field_funcs.h"
#include "game/dungeon_hud_funcs.h"
#include "game/field_ui_funcs.h"
#include "game/time_icon_funcs.h"

void FieldUi_Show(void)
{
    Addr timeIcon;
    Addr bgField;

    bgField = BgField_Get();
    if (bgField != 0) {
        timeIcon = TimeIcon_Get();
        if (BgField_IsDungeon((BgField *)bgField) != 0) {
            DungeonHud_Show();
            DungeonHud_PlayMotion2();
            if (timeIcon != 0) {
                TimeIcon_Hide((TimeIcon *)timeIcon);
            }
        } else {
            DungeonHud_Hide();
            if (timeIcon != 0) {
                TimeIcon_Show((TimeIcon *)timeIcon);
            }
        }
    }
}

void FieldUi_Enable(void)
{
    void *bgField = (void *)BgField_Get();
    if (bgField) {
        if (BgField_IsDungeon((BgField *)bgField)) {
            DungeonHud_Enable();
        } else {
            void *timeIcon = (void *)TimeIcon_Get();
            if (timeIcon)
                TimeIcon_Show((TimeIcon *)timeIcon);
        }
    }
}

void FieldUi_Disable(unsigned char immediate)
{
    void *bgField = (void *)BgField_Get();
    if (bgField) {
        if (BgField_IsDungeon((BgField *)bgField)) {
            DungeonHud_Disable();
        } else {
            void *timeIcon = (void *)TimeIcon_Get();
            if (timeIcon) {
                if (immediate)
                    TimeIcon_HideNow((TimeIcon *)timeIcon);
                else
                    TimeIcon_Hide((TimeIcon *)timeIcon);
            }
        }
    }
}
