#include "game/layout.h"

extern "C" {
#include "game/name_request.h"
struct V { float x, y; int z, w; V() {} V(float a, float b) : x(a), y(b) {} } __attribute__((aligned(16)));
struct S { char p[0x60]; char lay[0x60]; char fC0[0xD0]; V f190; char q[0x24]; int f1C4, f1C8, f1CC; char r[0xD4]; void *f2A4; char seq[0x10]; unsigned int state; NameRequest req; };
extern const char s_select_base_add[1], NameEntry_UpdateFinish_method[1], NameEntry_UpdateNick_method[1];
void Layout_PlayMotion(void *, int, int, int); int Layout_IsMotionStop(void *); void Layout_ShowPartNamed(void *, const char *, int); void NameEntry_SetPhase(void *, int); void NameEntry_SetState(void *, const char *, int);
void *StringList_Find(void *, int); void PopupDialog_SetMode(void *, int); void PopupDialog_SetNoPause(void *, int); void PopupDialog_SetSelection(void *, int); void PopupDialog_SetHideFrame(void *, unsigned char); int PopupDialog_IsOpen(void *); void PopupDialog_SetText(void *, void *, int);
void NameEntry_UpdateConfirm(S *s)
{
    switch (s->state) {
    case 0:
        Layout *l = (Layout *)s->lay;
        Layout_ShowPartNamed(l, s_select_base_add, 0);
        void *t = StringList_Find(s->f2A4, -1);
        char *w = s->fC0;
        PopupDialog_SetMode(w, 4);
        PopupDialog_SetNoPause(w, 0);
        PopupDialog_SetSelection(w, 1);
        PopupDialog_SetText(w, t, 0);
        V v(-96.0f, 35.0f);
        s->f190 = v;
        PopupDialog_SetHideFrame(w, 1);
        s->f1C8 = 4;
        s->f1CC = 3;
        Layout_PlayMotion(l, 5, 1, 0);
        NameEntry_SetPhase(s->seq, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(s->lay) == 1)
            NameEntry_SetPhase(s->seq, 2);
        break;
    case 2:
        if (!PopupDialog_IsOpen(s->fC0)) {
            if (s->f1C4 == 1) {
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
