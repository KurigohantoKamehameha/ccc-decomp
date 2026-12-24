#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/skill_icon.h"

extern "C" {
extern int Ui_AreAllDone(void);
extern int GameUi_GetNamePlateLayer(void);
extern int GameUi_GetDialogFrameLayer(void);
extern void Layout_SetLayer(Layout *, int);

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
