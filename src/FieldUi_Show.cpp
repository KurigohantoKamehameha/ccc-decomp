#include "game/funcs.h"
#include "game/dungeon_hud_funcs.h"
#include "game/time_icon_funcs.h"
#include "game/field_ui_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int BgField_IsDungeon(int);

void FieldUi_Show(void)
{
    int temp_s0;
    int temp_v0;

    temp_v0 = BgField_Get();
    if (temp_v0 != 0) {
        temp_s0 = TimeIcon_Get();
        if (BgField_IsDungeon(temp_v0) != 0) {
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

#ifdef __cplusplus
}
#endif
