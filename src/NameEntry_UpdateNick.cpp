#include "game/layout.h"

extern "C" {
#include "game/pad.h"
struct S { char p[0x60]; Layout lay; char padC0[0x1E8]; char seq[0x10]; int state; char q[0x34]; float cursorOffset, cursorOffsetY; char r[0x18]; int cursor; char t[0x1C]; int nickCursor, error, f338, tableMode; char edited; bool tableOpen; };
extern const char NameEntry_UpdateMessage_method[1], NameEntry_UpdateConfirm_method[1], NameEntry_UpdateName_method[1];
int NameEntry_IsPrevState(void *, const char *); void NameEntry_SetPhase(void *, int); void NameEntry_SetState(void *, const char *, int); void Layout_PlayMotion(Layout *, int, int, int); int Layout_IsMotionStop(Layout *); int NameEntry_UpdateCursor(S *); int MenuInput_IsCirclePressed(int);
char *NameEntry_GetTableChar(S *, int); void NameEntry_WriteNickChar(S *, char *); void NameEntry_DeleteNickChar(S *); void NameEntry_MoveNickCursorRight(S *); void NameEntry_MoveNickCursorLeft(S *); int NameEntry_UpdateButtons(S *, int, int); char *NameEntry_GetPressedKanji(S *);
inline bool Hit(int i) { return g_Pad.btn[i].pressed == 0; }
inline bool Edit(S *s)
{
    if (Hit(11) == true) { NameEntry_DeleteNickChar(s); return true; }
    if (Hit(7) == true) { NameEntry_MoveNickCursorRight(s); return true; }
    if (Hit(6) == true) { NameEntry_MoveNickCursorLeft(s); return true; }
    { int k = NameEntry_UpdateButtons(s, 1, 3); if (k) {
        if (k > 0) {
            if (s->error < 0) { NameEntry_SetPhase(s->seq, 4); }
            else { Layout_PlayMotion(&s->lay, 12, 1, 0); NameEntry_SetPhase(s->seq, 5); }
        } else { Layout_PlayMotion(&s->lay, 14, 1, 1); NameEntry_SetPhase(s->seq, 3); } return true; } return false; }
}
void NameEntry_UpdateNick(S *menu)
{
    int estate = menu->state;
    switch (estate) {
    case 0:
        if (NameEntry_IsPrevState(menu->seq, NameEntry_UpdateMessage_method) == 1 || NameEntry_IsPrevState(menu->seq, NameEntry_UpdateConfirm_method) == 1) {
            NameEntry_SetPhase(menu->seq, 2);
        } else {
            Layout_PlayMotion(&menu->lay, 14, 1, 0);
            NameEntry_SetPhase(menu->seq, 1);
        }
        break;
    case 1:
        if (Layout_IsMotionStop(&menu->lay) == 1)
            NameEntry_SetPhase(menu->seq, 2);
        break;
    case 2:
        if (NameEntry_UpdateCursor(menu))
            break;
        if (menu->tableMode != 3) {
            if (MenuInput_IsCirclePressed(-1) && menu->cursor) {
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
        if (Layout_IsMotionStop(&menu->lay) == 1)
            NameEntry_SetState(menu->seq, NameEntry_UpdateName_method, 0);
        break;
    case 4:
        NameEntry_SetState(menu->seq, NameEntry_UpdateMessage_method, 0);
        break;
    case 5:
        if (Layout_IsMotionStop(&menu->lay) == 1)
            NameEntry_SetState(menu->seq, NameEntry_UpdateConfirm_method, 0);
        break;
    }
    int n = menu->nickCursor;
    if (n >= 4)
        n = 3;
    menu->cursorOffset = n * 18.0f;
    menu->cursorOffsetY = 0.0f;
    menu->tableOpen = (estate >= 0) & (estate < 5);
}
}
