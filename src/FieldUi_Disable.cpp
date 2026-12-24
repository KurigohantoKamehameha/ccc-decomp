#include "game/time_icon_funcs.h"
#include "game/field_ui_funcs.h"
#include "game/dungeon_hud_funcs.h"

extern "C" {
void *BgField_Get(void);
int BgField_IsDungeon(void *);

void FieldUi_Disable(unsigned char flag)
{
    void *bg = BgField_Get();
    if (bg) {
        if (BgField_IsDungeon(bg)) {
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
}
