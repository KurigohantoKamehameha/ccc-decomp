#include "game/layout.h"

extern "C" {
#include "game/pad.h"
#include "game/name_entry.h"
extern const char NameEntry_UpdateMessage_method[1], NameEntry_UpdateConfirm_method[1], NameEntry_UpdateName_method[1];
int NameEntry_IsPrevState(void *, const char *);
void NameEntry_SetPhase(void *, int);
void NameEntry_SetState(void *, const char *, int);
void Layout_PlayMotion(Layout *, int, int, int);
int Layout_IsMotionStop(Layout *);
int NameEntry_UpdateCursor(NameEntry *);
int MenuInput_IsCirclePressed(int);
char *NameEntry_GetTableChar(NameEntry *, int);
void NameEntry_WriteNickChar(NameEntry *, char *);
void NameEntry_DeleteNickChar(NameEntry *);
void NameEntry_MoveNickCursorRight(NameEntry *);
void NameEntry_MoveNickCursorLeft(NameEntry *);
int NameEntry_UpdateButtons(NameEntry *, int, int);
char *NameEntry_GetPressedKanji(NameEntry *);

inline bool Hit(int i)
{
    return g_Pad.btn[i].pressed == 0;
}

inline bool Edit(NameEntry *s)
{
    if (Hit(11) == true) {
        NameEntry_DeleteNickChar(s);
        return true;
    }
    if (Hit(7) == true) {
        NameEntry_MoveNickCursorRight(s);
        return true;
    }
    if (Hit(6) == true) {
        NameEntry_MoveNickCursorLeft(s);
        return true;
    }
    {
        int k = NameEntry_UpdateButtons(s, 1, 3);
        if (k) {
            if (k > 0) {
                if (s->error < 0) {
                    NameEntry_SetPhase(&s->state, 4);
                } else {
                    Layout_PlayMotion(&s->layout, 12, 1, 0);
                    NameEntry_SetPhase(&s->state, 5);
                }
            } else {
                Layout_PlayMotion(&s->layout, 14, 1, 1);
                NameEntry_SetPhase(&s->state, 3);
            }
            return true;
        }
        return false;
    }
}

void NameEntry_UpdateNick(NameEntry *menu)
{
    int estate = menu->state.phase;
    switch (estate) {
    case 0:
        if (NameEntry_IsPrevState(&menu->state, NameEntry_UpdateMessage_method) == 1 ||
            NameEntry_IsPrevState(&menu->state, NameEntry_UpdateConfirm_method) == 1) {
            NameEntry_SetPhase(&menu->state, 2);
        } else {
            Layout_PlayMotion(&menu->layout, 14, 1, 0);
            NameEntry_SetPhase(&menu->state, 1);
        }
        break;
    case 1:
        if (Layout_IsMotionStop(&menu->layout) == 1)
            NameEntry_SetPhase(&menu->state, 2);
        break;
    case 2:
        if (NameEntry_UpdateCursor(menu))
            break;
        if (menu->tableMode != 3) {
            if (MenuInput_IsCirclePressed(-1) && menu->column) {
                NameEntry_WriteNickChar(menu, NameEntry_GetTableChar(menu, menu->tableMode));
            } else {
                Edit(menu);
            }
        } else {
            char *t = NameEntry_GetPressedKanji(menu);
            if (t) {
                NameEntry_WriteNickChar(menu, t);
            } else {
                Edit(menu);
            }
        }
        break;
    case 3:
        if (Layout_IsMotionStop(&menu->layout) == 1)
            NameEntry_SetState(&menu->state, NameEntry_UpdateName_method, 0);
        break;
    case 4:
        NameEntry_SetState(&menu->state, NameEntry_UpdateMessage_method, 0);
        break;
    case 5:
        if (Layout_IsMotionStop(&menu->layout) == 1)
            NameEntry_SetState(&menu->state, NameEntry_UpdateConfirm_method, 0);
        break;
    }
    int n = menu->nickCursor;
    if (n >= 4)
        n = 3;
    menu->cursorOffset.x = n * 18.0f;
    menu->cursorOffset.y = 0.0f;
    menu->tableOpen = (estate >= 0) & (estate < 5);
}
}
