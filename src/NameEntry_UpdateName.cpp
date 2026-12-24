#include "game/layout.h"

extern "C" {
#include "game/pad.h"
#include "game/name_request.h"

struct S {
    char p[0x60];
    Layout lay;
    char padC0[0x1E8];
    char seq[0x10];
    int state;
    NameRequest req;
    int pad2E8[2];
    float cursorOffset, cursorOffsetY;
    char r[0x18];
    int cursor;
    char t[0x14];
    int familyCursor, givenCursor, nickCursor, error, f338, tableMode;
    unsigned char edited, tableOpen, scrollLocked;
};

extern const char NameEntry_UpdateNick_method[1], NameEntry_UpdateMessage_method[1], NameEntry_UpdateGender_method[1],
    s_enter_chara[1], s_select_base_add[1];
int NameEntry_IsPrevState(void *, const char *);
void NameEntry_SetPhase(void *, int);
void NameEntry_SetState(void *, const char *, int);
void Layout_PlayMotion(Layout *, int, int, int);
int Layout_IsMotionStop(Layout *);
bool NameEntry_UpdateCursor(S *);
int MenuInput_IsCirclePressed(int);
void Layout_SetPartNamed(Layout *, const char *, int);
void Layout_ShowPartNamed(Layout *, const char *, int);
char *NameEntry_GetTableChar(S *, int);
void NameEntry_WriteFamilyNameChar(S *, char *);
void NameEntry_WriteGivenNameChar(S *, char *);
void NameEntry_DeleteFamilyNameChar(S *);
void NameEntry_DeleteGivenNameChar(S *);
void NameEntry_MoveFamilyNameCursorLeft(S *);
void NameEntry_MoveGivenNameCursorLeft(S *);
void NameEntry_MoveFamilyNameCursorRight(S *);
void NameEntry_MoveGivenNameCursorRight(S *);
int NameEntry_UpdateButtons(S *, int, int);
char *NameEntry_GetPressedKanji(S *);
}

inline bool Hit(int i)
{
    return g_Pad.btn[i].pressed == 0;
}

inline void Edit(S *s, bool &first)
{
    if (Hit(11) == 1) {
        if (first)
            NameEntry_DeleteFamilyNameChar(s);
        else
            NameEntry_DeleteGivenNameChar(s);
    } else if (Hit(6) == 1) {
        if (first)
            NameEntry_MoveFamilyNameCursorLeft(s);
        else
            NameEntry_MoveGivenNameCursorLeft(s);
    } else if (Hit(7) == 1) {
        if (first)
            NameEntry_MoveFamilyNameCursorRight(s);
        else
            NameEntry_MoveGivenNameCursorRight(s);
    } else {
        int r = NameEntry_UpdateButtons(s, 0, 3);
        if (r) {
            if (r > 0) {
                if (s->error < 0)
                    NameEntry_SetPhase(s->seq, 3);
                else
                    NameEntry_SetPhase(s->seq, 4);
            } else {
                NameEntry_SetPhase(s->seq, 5);
            }
        }
    }
}

extern "C" void NameEntry_UpdateName(void *entry)
{
    ((S *)entry)->tableOpen = 1;
    bool first = !((S *)entry)->edited;
    switch (((S *)entry)->state) {
    case 0:
        if (NameEntry_IsPrevState(((S *)entry)->seq, NameEntry_UpdateNick_method) == 1 ||
            NameEntry_IsPrevState(((S *)entry)->seq, NameEntry_UpdateMessage_method) == 1) {
            NameEntry_SetPhase(((S *)entry)->seq, 2);
        } else {
            Layout *l = &((S *)entry)->lay;
            Layout_PlayMotion(l, 11, 1, 0);
            NameRequest *r = &((S *)entry)->req;
            if (r->index == 0)
                Layout_SetPartNamed(l, s_enter_chara, 0x12D0001);
            else
                Layout_SetPartNamed(l, s_enter_chara, 0x12D0002);
            Layout_ShowPartNamed(l, s_select_base_add, 1);
            NameEntry_SetPhase(((S *)entry)->seq, 1);
        }
        break;
    case 1:
        if (Layout_IsMotionStop(&((S *)entry)->lay) == 1)
            NameEntry_SetPhase(((S *)entry)->seq, 2);
        break;
    case 2:
        if (NameEntry_UpdateCursor((S *)entry))
            break;
        if (((S *)entry)->tableMode != 3) {
            if (MenuInput_IsCirclePressed(-1) && ((S *)entry)->cursor) {
                if (first)
                    NameEntry_WriteFamilyNameChar((S *)entry, NameEntry_GetTableChar((S *)entry, ((S *)entry)->tableMode));
                else
                    NameEntry_WriteGivenNameChar((S *)entry, NameEntry_GetTableChar((S *)entry, ((S *)entry)->tableMode));
            } else {
                Edit((S *)entry, first);
            }
        } else {
            char *t = NameEntry_GetPressedKanji((S *)entry);
            if (t) {
                if (first)
                    NameEntry_WriteFamilyNameChar((S *)entry, t);
                else
                    NameEntry_WriteGivenNameChar((S *)entry, t);
            } else {
                Edit((S *)entry, first);
            }
        }
        break;
    case 5: {
        NameRequest *r = &((S *)entry)->req;
        if (r->index == 0) {
            Layout_PlayMotion(&((S *)entry)->lay, 1, 1, 1);
            ((S *)entry)->scrollLocked = 1;
        } else {
            Layout_PlayMotion(&((S *)entry)->lay, 4, 1, 1);
            ((S *)entry)->scrollLocked = 1;
        }
        NameEntry_SetPhase(((S *)entry)->seq, 6);
        break;
    }
    case 6:
        if (Layout_IsMotionStop(&((S *)entry)->lay) == 1) {
            NameEntry_SetState(((S *)entry)->seq, NameEntry_UpdateGender_method, 0);
            ((S *)entry)->tableOpen = 0;
            ((S *)entry)->scrollLocked = 0;
        }
        break;
    case 4:
        NameEntry_SetState(((S *)entry)->seq, NameEntry_UpdateNick_method, 0);
        break;
    case 3:
        NameEntry_SetState(((S *)entry)->seq, NameEntry_UpdateMessage_method, 0);
        break;
    }
    if (first) {
        ((S *)entry)->cursorOffset = ((S *)entry)->familyCursor * 18.0f;
        ((S *)entry)->cursorOffsetY = 0.0f;
    } else {
        int n = ((S *)entry)->givenCursor;
        if (n >= 4)
            n = 3;
        ((S *)entry)->cursorOffset = n * 18 + 80;
        ((S *)entry)->cursorOffsetY = 0.0f;
    }
}
