#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
typedef struct { char pad[0x50]; Layout layout; char padB0[0x18]; unsigned int flags; } State;
extern int Ui_AreAllDone(void);
extern int GameUi_GetNamePlateLayer(void);
extern int GameUi_GetDialogFrameLayer(void);
extern void Layout_SetLayer(Layout *, int);
void SkillIcon_Draw(State *s)
{
    int update = 0;
    if (s->flags & 7)
        update = 1;
    if (!Ui_AreAllDone())
        update = 0;
    if (update) {
        int first = GameUi_GetNamePlateLayer();
        int second = GameUi_GetDialogFrameLayer();
        Layout *layout = &s->layout;
        if ((first & second) < 0) {
            Layout_SetLayer(layout, 0);
        } else {
            if (second >= first)
                first = second;
            Layout_SetLayer(layout, first);
        }
        Layout_Draw(layout);
    }
    s->flags &= 8;
}
