#include "game/screen_state.h"
#include "game/vec.h"
#include "game/name_entry_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/string_list_funcs.h"

extern "C" {
typedef struct CursorScreen {
    char pad00[0xC0];
    char panel[0xD0];
    Vec2A origin;
    char pad1A0[0x104];
    void *table;
    char state[16];
    int step;
    char pad2BC[0x34];
    float x, y;
    char pad2F8[0x30];
    int first, last, nick, index;
    char pad338[8];
    unsigned char nextField, active;
} CursorScreen;

extern const ScreenStateFunc NameEntry_UpdateName_method;
extern const ScreenStateFunc NameEntry_UpdateNick_method;

void NameEntry_UpdateMessage(void *screen)
{
    int step = ((CursorScreen *)screen)->step;
    ((CursorScreen *)screen)->y = 0.0f;
    if (NameEntry_IsPrevState((ScreenState *)(((CursorScreen *)screen)->state), NameEntry_UpdateName_method)) {
        if (!((CursorScreen *)screen)->nextField) {
            ((CursorScreen *)screen)->x = (float)(((CursorScreen *)screen)->first * 18);
        } else {
            int last = ((CursorScreen *)screen)->last;
            if (last >= 4)
                last = 3;
            ((CursorScreen *)screen)->x = (float)(last * 18 + 80);
        }
    } else if (NameEntry_IsPrevState((ScreenState *)(((CursorScreen *)screen)->state), NameEntry_UpdateNick_method) ==
               1) {
        ((CursorScreen *)screen)->x = (float)(((CursorScreen *)screen)->nick * 18);
    }
    ((CursorScreen *)screen)->active = 1;
    switch (step) {
    case 0: {
        void *entry = (void *)StringList_Find(((CursorScreen *)screen)->table, ((CursorScreen *)screen)->index);
        PopupDialog_SetMode((PopupDialog *)(((CursorScreen *)screen)->panel), 1);
        PopupDialog_SetText((PopupDialog *)(((CursorScreen *)screen)->panel), (const char *)entry, 0);
        Vec2A origin;
        origin.x = 0.0f;
        origin.y = 0.0f;
        ((CursorScreen *)screen)->origin = origin;
        NameEntry_SetPhase((ScreenState *)(((CursorScreen *)screen)->state), 1);
        break;
    }
    case 1:
        if (!PopupDialog_IsOpen((PopupDialog *)(((CursorScreen *)screen)->panel)))
            NameEntry_SetPhase((ScreenState *)(((CursorScreen *)screen)->state), 2);
        break;
    case 2:
        NameEntry_RestoreState(((CursorScreen *)screen)->state);
        break;
    }
}
}
