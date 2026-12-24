#include "game/screen_state.h"
#include "game/layout.h"
#include "game/vec_copy.h"

extern "C" {
#include "game/name_request.h"
#include "game/name_entry.h"
#include "game/layout_funcs.h"
#include "game/name_entry_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/string_list_funcs.h"
extern const char s_select_base_add[1];
extern const ScreenStateFunc NameEntry_UpdateFinish_method;
extern const ScreenStateFunc NameEntry_UpdateNick_method;

void NameEntry_UpdateConfirm(NameEntry *nameEntry)
{
    switch ((*(unsigned int *)&nameEntry->state.phase)) {
    case 0:
        Layout *l = (Layout *)((char *)&nameEntry->layout);
        Layout_ShowPartNamed(l, s_select_base_add, 0);
        void *t = (void *)StringList_Find(nameEntry->strings, -1);
        char *w = ((char *)&nameEntry->dialog);
        PopupDialog_SetMode((PopupDialog *)w, 4);
        PopupDialog_SetNoPause((PopupDialog *)w, 0);
        PopupDialog_SetLayer((PopupDialog *)w, 1);
        PopupDialog_SetText((PopupDialog *)w, (const char *)t, 0);
        Pos2W v(-96.0f, 35.0f);
        (*(Pos2W *)&nameEntry->dialog.offset) = v;
        PopupDialog_SetHideDim((PopupDialog *)w, 1);
        nameEntry->dialog.yesSound = 4;
        nameEntry->dialog.noSound = 3;
        Layout_PlayMotion(l, 5, 1, 0);
        NameEntry_SetPhase(&nameEntry->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&nameEntry->layout) == 1)
            NameEntry_SetPhase(&nameEntry->state, 2);
        break;
    case 2:
        if (!PopupDialog_IsOpen(&nameEntry->dialog)) {
            if (nameEntry->dialog.choice == 1) {
                Layout_PlayMotion(&nameEntry->layout, 13, 0, 0);
                NameEntry_SetPhase(&nameEntry->state, 4);
            } else {
                NameEntry_SetPhase(&nameEntry->state, 3);
            }
        }
        break;
    case 3:
        char *seq = ((char *)&nameEntry->state);
        NameEntry_SetPhase((ScreenState *)seq, 5);
        NameRequest r = (*(NameRequest *)&nameEntry->params);
        r.x = 1;
        NameEntry_SetParam((NameEntryView *)seq, &r);
        break;
    case 4:
        if (Layout_IsMotionStop(&nameEntry->layout) == 1)
            NameEntry_SetPhase(&nameEntry->state, 5);
        break;
    case 5: {
        NameRequest r = (*(NameRequest *)&nameEntry->params);
        if (r.x) {
            Layout_ShowPartNamed(&nameEntry->layout, s_select_base_add, 0);
            NameEntry_SetState(&nameEntry->state, NameEntry_UpdateFinish_method, 0);
        } else {
            Layout_ShowPartNamed(&nameEntry->layout, s_select_base_add, 1);
            NameEntry_SetState(&nameEntry->state, NameEntry_UpdateNick_method, 0);
        }
        NameEntry_SetParam((NameEntryView *)&nameEntry->state, &r);
        break;
    }
    }
}
}
