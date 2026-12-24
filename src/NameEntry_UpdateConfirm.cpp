#include "game/layout.h"

extern "C" {
#include "game/name_request.h"
struct V { float x, y; int z, w; V() {} V(float a, float b) : x(a), y(b) {} } __attribute__((aligned(16)));
struct S { char p[0x60]; char lay[0x60]; char dialog[0xD0]; V dialogOffset; char q[0x24]; int dialogChoice, dialogYesSound, dialogNoSound; char r[0xD4]; void *strings; char seq[0x10]; unsigned int state; NameRequest req; };
extern const char s_select_base_add[1], NameEntry_UpdateFinish_method[1], NameEntry_UpdateNick_method[1];
void Layout_PlayMotion(void *, int, int, int); int Layout_IsMotionStop(void *); void Layout_ShowPartNamed(void *, const char *, int); void NameEntry_SetPhase(void *, int); void NameEntry_SetState(void *, const char *, int);
void *StringList_Find(void *, int); void PopupDialog_SetMode(void *, int); void PopupDialog_SetNoPause(void *, int); void PopupDialog_SetLayer(void *, int); void PopupDialog_SetHideDim(void *, unsigned char); int PopupDialog_IsOpen(void *); void PopupDialog_SetText(void *, void *, int);
void NameEntry_UpdateConfirm(S *s)
{
    switch (s->state) {
    case 0:
        Layout *l = (Layout *)s->lay;
        Layout_ShowPartNamed(l, s_select_base_add, 0);
        void *t = StringList_Find(s->strings, -1);
        char *w = s->dialog;
        PopupDialog_SetMode(w, 4);
        PopupDialog_SetNoPause(w, 0);
        PopupDialog_SetLayer(w, 1);
        PopupDialog_SetText(w, t, 0);
        V v(-96.0f, 35.0f);
        s->dialogOffset = v;
        PopupDialog_SetHideDim(w, 1);
        s->dialogYesSound = 4;
        s->dialogNoSound = 3;
        Layout_PlayMotion(l, 5, 1, 0);
        NameEntry_SetPhase(s->seq, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(s->lay) == 1)
            NameEntry_SetPhase(s->seq, 2);
        break;
    case 2:
        if (!PopupDialog_IsOpen(s->dialog)) {
            if (s->dialogChoice == 1) {
                Layout_PlayMotion(s->lay, 13, 0, 0);
                NameEntry_SetPhase(s->seq, 4);
            } else {
                NameEntry_SetPhase(s->seq, 3);
            }
        }
        break;
    case 3:
        char *seq = s->seq;
        NameEntry_SetPhase(seq, 5);
        NameRequest r = s->req;
        r.x = 1;
        NameEntry_SetParam(seq, &r);
        break;
    case 4:
        if (Layout_IsMotionStop(s->lay) == 1)
            NameEntry_SetPhase(s->seq, 5);
        break;
    case 5:
        {
            NameRequest r = s->req;
            if (r.x) {
                Layout_ShowPartNamed(s->lay, s_select_base_add, 0);
                NameEntry_SetState(s->seq, NameEntry_UpdateFinish_method, 0);
            } else {
                Layout_ShowPartNamed(s->lay, s_select_base_add, 1);
                NameEntry_SetState(s->seq, NameEntry_UpdateNick_method, 0);
            }
            NameEntry_SetParam(s->seq, &r);
            break;
        }
    }
}
}
