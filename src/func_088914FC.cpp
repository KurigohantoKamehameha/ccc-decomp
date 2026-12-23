#include "game/layout.h"

extern "C" {
#include "game/pad.h"
#include "game/name_request.h"
struct S { char p[0x60]; Layout lay; char padC0[0x1E8]; char seq[0x10]; int state; NameRequest req; int pad2E8[2]; float f2F0, f2F4; char r[0x18]; int f310; char t[0x14]; int f328, f32C, f330, f334, f338, f33C; unsigned char f340, f341, f342; };
extern const char D_089B7FB0[1], D_089B7FB8[1], D_089B7FC8[1], D_089B84D0[1], D_089B8354[1];
int NameEntry_IsPrevState(void *, const char *); void NameEntry_SetPhase(void *, int); void NameEntry_SetState(void *, const char *, int); void Layout_PlayMotion(Layout *, int, int, int); int Layout_IsMotionStop(Layout *); bool NameEntry_UpdateCursor(S *); int MenuInput_IsCirclePressed(int); void Layout_SetPartNamed(Layout *, const char *, int); void Layout_ShowPartNamed(Layout *, const char *, int);
char *func_0888FA2C(S *, int); void NameEntry_WriteFirstNameChar(S *, char *); void NameEntry_WriteLastNameChar(S *, char *); void func_0889020C(S *); void func_08890308(S *); void func_08890874(S *); void func_088908B8(S *); void NameEntry_MoveFirstNameCursor(S *); void NameEntry_MoveLastNameCursor(S *); int func_0888F3E4(S *, int, int); char *func_0888FD20(S *);
}
inline bool Hit(int i) { return g_Pad.btn[i].pressed == 0; }
inline void Edit(S *s, bool &first)
{
    if (Hit(11) == 1) {
        if (first) func_0889020C(s);
        else func_08890308(s);
    } else if (Hit(6) == 1) {
        if (first) func_08890874(s);
        else func_088908B8(s);
    } else if (Hit(7) == 1) {
        if (first) NameEntry_MoveFirstNameCursor(s);
        else NameEntry_MoveLastNameCursor(s);
    } else {
        int r = func_0888F3E4(s, 0, 3);
        if (r) {
            if (r > 0) {
                if (s->f334 < 0) NameEntry_SetPhase(s->seq, 3);
                else NameEntry_SetPhase(s->seq, 4);
            } else {
                NameEntry_SetPhase(s->seq, 5);
            }
        }
    }
}
extern "C" void func_088914FC(S *s)
{
    s->f341 = 1;
    bool first = !s->f340;
    switch (s->state) {
    case 0:
        if (NameEntry_IsPrevState(s->seq, D_089B7FB0) == 1 || NameEntry_IsPrevState(s->seq, D_089B7FB8) == 1) {
            NameEntry_SetPhase(s->seq, 2);
        } else {
            Layout *l = &s->lay;
            Layout_PlayMotion(l, 11, 1, 0);
            NameRequest *r = &s->req;
            if (r->index == 0) Layout_SetPartNamed(l, D_089B84D0, 0x12D0001);
            else Layout_SetPartNamed(l, D_089B84D0, 0x12D0002);
            Layout_ShowPartNamed(l, D_089B8354, 1);
            NameEntry_SetPhase(s->seq, 1);
        }
        break;
    case 1:
        if (Layout_IsMotionStop(&s->lay) == 1) NameEntry_SetPhase(s->seq, 2);
        break;
    case 2:
        if (NameEntry_UpdateCursor(s)) break;
        if (s->f33C != 3) {
            if (MenuInput_IsCirclePressed(-1) && s->f310) {
                if (first) NameEntry_WriteFirstNameChar(s, func_0888FA2C(s, s->f33C));
                else NameEntry_WriteLastNameChar(s, func_0888FA2C(s, s->f33C));
            } else {
                Edit(s, first);
            }
        } else {
            char *t = func_0888FD20(s);
            if (t) {
                if (first) NameEntry_WriteFirstNameChar(s, t);
                else NameEntry_WriteLastNameChar(s, t);
            } else {
                Edit(s, first);
            }
        }
        break;
    case 5: {
        NameRequest *r = &s->req;
        if (r->index == 0) {
            Layout_PlayMotion(&s->lay, 1, 1, 1);
            s->f342 = 1;
        } else {
            Layout_PlayMotion(&s->lay, 4, 1, 1);
            s->f342 = 1;
        }
        NameEntry_SetPhase(s->seq, 6);
        break;
    }
    case 6:
        if (Layout_IsMotionStop(&s->lay) == 1) {
            NameEntry_SetState(s->seq, D_089B7FC8, 0);
            s->f341 = 0;
            s->f342 = 0;
        }
        break;
    case 4:
        NameEntry_SetState(s->seq, D_089B7FB0, 0);
        break;
    case 3:
        NameEntry_SetState(s->seq, D_089B7FB8, 0);
        break;
    }
    if (first) {
        s->f2F0 = s->f328 * 18.0f;
        s->f2F4 = 0.0f;
    } else {
        int n = s->f32C;
        if (n >= 4) n = 3;
        s->f2F0 = n * 18 + 80;
        s->f2F4 = 0.0f;
    }
}
