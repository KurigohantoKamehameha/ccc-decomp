#include "game/screen_state.h"
#include "game/layout.h"

extern "C" {
#include "game/name_request.h"
#include "game/layout_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/name_entry_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"

struct NameEntry {
    char p[0x60];
    Layout lay;
    char padC0[0x1E8];
    char seq[0x10];
    int state;
    NameRequest req;
};

extern const ScreenStateFunc NameEntry_UpdateName_method;

void NameEntry_UpdateGender(NameEntry *nameEntry)
{
    switch (nameEntry->state) {
    case 0:
        NameEntry_SetPhase((ScreenState *)nameEntry->seq, 1);
        break;
    case 1:
        if (MenuInput_IsCirclePressed(3)) {
            NameEntry_SetPhase((ScreenState *)nameEntry->seq, 3);
            NameRequest r = nameEntry->req;
            if (r.index == 0)
                Layout_PlayMotion(&nameEntry->lay, 1, 1, 0);
            else
                Layout_PlayMotion(&nameEntry->lay, 4, 1, 0);
        } else if (MenuInput_IsLPressed(0) || MenuInput_IsLeftPressed(0)) {
            NameRequest r = nameEntry->req;
            if (r.index == 1) {
                r.index = 0;
                Layout_PlayMotion(&nameEntry->lay, 3, 1, 0);
                NameEntry_SetParam((NameEntryView *)nameEntry->seq, &r);
                NameEntry_SetPhase((ScreenState *)nameEntry->seq, 2);
                Se_Play(SE_CURSOR);
            }
        } else if (MenuInput_IsRPressed(0) || MenuInput_IsRightPressed(0)) {
            NameRequest r = nameEntry->req;
            if (r.index == 0) {
                r.index = 1;
                Layout_PlayMotion(&nameEntry->lay, 2, 1, 0);
                NameEntry_SetParam((NameEntryView *)nameEntry->seq, &r);
                NameEntry_SetPhase((ScreenState *)nameEntry->seq, 2);
                Se_Play(SE_CURSOR);
            }
        }
        break;
    case 2: {
        NameRequest r;
        int i;
        r.index = nameEntry->req.index;
        for (i = 0; i < 12; ++i)
            r.last[i] = nameEntry->req.last[i];
        for (i = 0; i < 12; ++i)
            r.first[i] = nameEntry->req.first[i];
        for (i = 0; i < 12; ++i)
            r.nick[i] = nameEntry->req.nick[i];
        r.x = nameEntry->req.x;
        r.y = nameEntry->req.y;
        NameRequest *pr = &r;
        int moved = 0;
        if (MenuInput_IsLPressed(0) || MenuInput_IsLeftPressed(0)) {
            if (r.index == 1) {
                Layout_ReverseMotion(&nameEntry->lay);
                r.index = 0;
                moved = 1;
                Se_Play(SE_CURSOR);
            }
        } else if (MenuInput_IsRPressed(0) || MenuInput_IsRightPressed(0)) {
            if (r.index == 0) {
                Layout_ReverseMotion(&nameEntry->lay);
                moved = 1;
                r.index = moved;
                Se_Play(SE_CURSOR);
            }
        }
        if (!moved && Layout_IsMotionStop(&nameEntry->lay) == 1)
            NameEntry_SetPhase((ScreenState *)nameEntry->seq, 1);
        NameEntry_SetParam((NameEntryView *)nameEntry->seq, &r);
        break;
    }
    case 3:
        if (Layout_IsMotionStop(&nameEntry->lay) == 1)
            NameEntry_SetState((ScreenState *)nameEntry->seq, NameEntry_UpdateName_method, 0);
        break;
    }
}
}
