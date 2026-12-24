#include "game/layout.h"

extern "C" {
#include "game/name_request.h"
struct S { char p[0x60]; Layout lay; char padC0[0x1E8]; char seq[0x10]; int state; NameRequest req; };
extern const char NameEntry_UpdateName_method[1];
void NameEntry_SetPhase(void *, int); void NameEntry_SetState(void *, const char *, int); void Layout_PlayMotion(Layout *, int, int, int); int Layout_IsMotionStop(Layout *); void Layout_ReverseMotion(Layout *);
int MenuInput_IsCirclePressed(int); int MenuInput_IsLPressed(int); int MenuInput_IsLeftPressed(int); int MenuInput_IsRPressed(int); int MenuInput_IsRightPressed(int);
void NameEntry_UpdateGender(S *s)
{
    switch (s->state) {
    case 0:
        NameEntry_SetPhase(s->seq, 1);
        break;
    case 1:
        if (MenuInput_IsCirclePressed(3)) {
            NameEntry_SetPhase(s->seq, 3);
            NameRequest r = s->req;
            if (r.index == 0)
                Layout_PlayMotion(&s->lay, 1, 1, 0);
            else
                Layout_PlayMotion(&s->lay, 4, 1, 0);
        } else if (MenuInput_IsLPressed(0) || MenuInput_IsLeftPressed(0)) {
            NameRequest r = s->req;
            if (r.index == 1) {
                r.index = 0;
                Layout_PlayMotion(&s->lay, 3, 1, 0);
                NameEntry_SetParam(s->seq, &r);
                NameEntry_SetPhase(s->seq, 2);
                Se_Play(2);
            }
        } else if (MenuInput_IsRPressed(0) || MenuInput_IsRightPressed(0)) {
            NameRequest r = s->req;
            if (r.index == 0) {
                r.index = 1;
                Layout_PlayMotion(&s->lay, 2, 1, 0);
                NameEntry_SetParam(s->seq, &r);
                NameEntry_SetPhase(s->seq, 2);
                Se_Play(2);
            }
        }
        break;
    case 2:
        {
            NameRequest r;
            int i;
            r.index = s->req.index;
            for (i = 0; i < 12; ++i)
                r.last[i] = s->req.last[i];
            for (i = 0; i < 12; ++i)
                r.first[i] = s->req.first[i];
            for (i = 0; i < 12; ++i)
                r.nick[i] = s->req.nick[i];
            r.x = s->req.x;
            r.y = s->req.y;
            NameRequest *pr = &r;
            int moved = 0;
            if (MenuInput_IsLPressed(0) || MenuInput_IsLeftPressed(0)) {
                if (r.index == 1) {
                    Layout_ReverseMotion(&s->lay);
                    r.index = 0;
                    moved = 1;
                    Se_Play(2);
                }
            } else if (MenuInput_IsRPressed(0) || MenuInput_IsRightPressed(0)) {
                if (r.index == 0) {
                    Layout_ReverseMotion(&s->lay);
                    moved = 1;
                    r.index = moved;
                    Se_Play(2);
                }
            }
            if (!moved && Layout_IsMotionStop(&s->lay) == 1)
                NameEntry_SetPhase(s->seq, 1);
            NameEntry_SetParam(s->seq, &r);
            break;
        }
    case 3:
        if (Layout_IsMotionStop(&s->lay) == 1)
            NameEntry_SetState(s->seq, NameEntry_UpdateName_method, 0);
        break;
    }
}
}
