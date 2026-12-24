#include "game/layout.h"
#include "game/vec_copy.h"

extern "C" {
#include "game/name_request.h"
#include "game/name_entry.h"
extern const char s_select_base_add[1], NameEntry_UpdateFinish_method[1], NameEntry_UpdateNick_method[1];
void Layout_PlayMotion(void *, int, int, int);
int Layout_IsMotionStop(void *);
void Layout_ShowPartNamed(void *, const char *, int);
void NameEntry_SetPhase(void *, int);
void NameEntry_SetState(void *, const char *, int);
void *StringList_Find(void *, int);
void PopupDialog_SetMode(void *, int);
void PopupDialog_SetNoPause(void *, int);
void PopupDialog_SetLayer(void *, int);
void PopupDialog_SetHideDim(void *, unsigned char);
int PopupDialog_IsOpen(void *);
void PopupDialog_SetText(void *, void *, int);

void NameEntry_UpdateConfirm(NameEntry *nameEntry)
{
    switch ((*(unsigned int *)&nameEntry->state.phase)) {
    case 0:
        Layout *l = (Layout *)((char *)&nameEntry->layout);
        Layout_ShowPartNamed(l, s_select_base_add, 0);
        void *t = StringList_Find(nameEntry->strings, -1);
        char *w = ((char *)&nameEntry->dialog);
        PopupDialog_SetMode(w, 4);
        PopupDialog_SetNoPause(w, 0);
        PopupDialog_SetLayer(w, 1);
        PopupDialog_SetText(w, t, 0);
        Pos2W v(-96.0f, 35.0f);
        (*(Pos2W *)&nameEntry->dialog.offset) = v;
        PopupDialog_SetHideDim(w, 1);
        nameEntry->dialog.yesSound = 4;
        nameEntry->dialog.noSound = 3;
        Layout_PlayMotion(l, 5, 1, 0);
        NameEntry_SetPhase(((char *)&nameEntry->state), 1);
        break;
    case 1:
        if (Layout_IsMotionStop(((char *)&nameEntry->layout)) == 1)
            NameEntry_SetPhase(((char *)&nameEntry->state), 2);
        break;
    case 2:
        if (!PopupDialog_IsOpen(((char *)&nameEntry->dialog))) {
            if (nameEntry->dialog.choice == 1) {
                Layout_PlayMotion(((char *)&nameEntry->layout), 13, 0, 0);
                NameEntry_SetPhase(((char *)&nameEntry->state), 4);
            } else {
                NameEntry_SetPhase(((char *)&nameEntry->state), 3);
            }
        }
        break;
    case 3:
        char *seq = ((char *)&nameEntry->state);
        NameEntry_SetPhase(seq, 5);
        NameRequest r = (*(NameRequest *)&nameEntry->params);
        r.x = 1;
        NameEntry_SetParam(seq, &r);
        break;
    case 4:
        if (Layout_IsMotionStop(((char *)&nameEntry->layout)) == 1)
            NameEntry_SetPhase(((char *)&nameEntry->state), 5);
        break;
    case 5: {
        NameRequest r = (*(NameRequest *)&nameEntry->params);
        if (r.x) {
            Layout_ShowPartNamed(((char *)&nameEntry->layout), s_select_base_add, 0);
            NameEntry_SetState(((char *)&nameEntry->state), NameEntry_UpdateFinish_method, 0);
        } else {
            Layout_ShowPartNamed(((char *)&nameEntry->layout), s_select_base_add, 1);
            NameEntry_SetState(((char *)&nameEntry->state), NameEntry_UpdateNick_method, 0);
        }
        NameEntry_SetParam(((char *)&nameEntry->state), &r);
        break;
    }
    }
}
}
