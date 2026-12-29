#include "game/name_entry.h"
#include "game/screen_state.h"
#include "game/layout.h"

extern "C" {
#include "game/name_request.h"
#include "game/layout_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/name_entry_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"

extern const ScreenStateFunc NameEntry_UpdateName_method;

void NameEntry_UpdateGender(NameEntry *nameEntry)
{
    switch (nameEntry->state.phase) {
    case 0:
        NameEntry_SetPhase((ScreenState *)((char *)&nameEntry->state), 1);
        break;
    case 1:
        if (MenuInput_IsCirclePressed(3)) {
            NameEntry_SetPhase((ScreenState *)((char *)&nameEntry->state), 3);
            NameRequest r = (*(NameRequest *)&nameEntry->params);
            if (r.index == 0)
                Layout_PlayMotion(&nameEntry->layout, 1, 1, 0);
            else
                Layout_PlayMotion(&nameEntry->layout, 4, 1, 0);
        } else if (MenuInput_IsLPressed(0) || MenuInput_IsLeftPressed(0)) {
            NameRequest r = (*(NameRequest *)&nameEntry->params);
            if (r.index == 1) {
                r.index = 0;
                Layout_PlayMotion(&nameEntry->layout, 3, 1, 0);
                NameEntry_SetParam((NameEntryView *)((char *)&nameEntry->state), &r);
                NameEntry_SetPhase((ScreenState *)((char *)&nameEntry->state), 2);
                Se_Play(SE_CURSOR);
            }
        } else if (MenuInput_IsRPressed(0) || MenuInput_IsRightPressed(0)) {
            NameRequest r = (*(NameRequest *)&nameEntry->params);
            if (r.index == 0) {
                r.index = 1;
                Layout_PlayMotion(&nameEntry->layout, 2, 1, 0);
                NameEntry_SetParam((NameEntryView *)((char *)&nameEntry->state), &r);
                NameEntry_SetPhase((ScreenState *)((char *)&nameEntry->state), 2);
                Se_Play(SE_CURSOR);
            }
        }
        break;
    case 2: {
        NameRequest r;
        int i;
        r.index = nameEntry->params.index;
        for (i = 0; i < 12; ++i)
            r.last[i] = nameEntry->params.givenName[i];
        for (i = 0; i < 12; ++i)
            r.first[i] = nameEntry->params.familyName[i];
        for (i = 0; i < 12; ++i)
            r.nick[i] = nameEntry->params.nickName[i];
        r.x = nameEntry->params.tableColumn;
        r.y = nameEntry->params.tableRow;
        NameRequest *pr = &r;
        int moved = 0;
        if (MenuInput_IsLPressed(0) || MenuInput_IsLeftPressed(0)) {
            if (r.index == 1) {
                Layout_ReverseMotion(&nameEntry->layout);
                r.index = 0;
                moved = 1;
                Se_Play(SE_CURSOR);
            }
        } else if (MenuInput_IsRPressed(0) || MenuInput_IsRightPressed(0)) {
            if (r.index == 0) {
                Layout_ReverseMotion(&nameEntry->layout);
                moved = 1;
                r.index = moved;
                Se_Play(SE_CURSOR);
            }
        }
        if (!moved && Layout_IsMotionStop(&nameEntry->layout) == 1)
            NameEntry_SetPhase((ScreenState *)((char *)&nameEntry->state), 1);
        NameEntry_SetParam((NameEntryView *)((char *)&nameEntry->state), &r);
        break;
    }
    case 3:
        if (Layout_IsMotionStop(&nameEntry->layout) == 1)
            NameEntry_SetState((ScreenState *)((char *)&nameEntry->state), NameEntry_UpdateName_method, 0);
        break;
    }
}
}
