#include "game/time_icon_funcs.h"
#include "game/dungeon_hud_funcs.h"
#include "game/field_ui_funcs.h"

extern "C" {
void *BgField_Get(void);
int BgField_IsDungeon(void *);

void FieldUi_Enable(void)
{
    void *bg = BgField_Get();
    if (bg) {
        if (BgField_IsDungeon(bg)) {
            DungeonHud_Enable();
        } else {
            void *x = (void *)TimeIcon_Get();
            if (x)
                TimeIcon_Show((int)x);
        }
    }
}
}
