#include "game/layout.h"
#include "game/skill_icon.h"
#include "game/game_ui_funcs.h"
#include "game/layout_funcs.h"
#include "game/skill_icon_funcs.h"
#include "game/ui_funcs.h"

extern "C" {
void SkillIcon_Draw(SkillIcon *icon)
{
    int update = 0;
    if (icon->flags & 7)
        update = 1;
    if (!Ui_AreAllDone())
        update = 0;
    if (update) {
        int first = GameUi_GetNamePlateLayer();
        int second = GameUi_GetDialogFrameLayer();
        Layout *layout = &icon->layout;
        if ((first & second) < 0) {
            Layout_SetLayer(layout, 0);
        } else {
            if (second >= first)
                first = second;
            Layout_SetLayer(layout, first);
        }
        Layout_Draw(layout);
    }
    icon->flags &= 8;
}
}
