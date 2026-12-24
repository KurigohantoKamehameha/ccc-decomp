#include "game/layout.h"

struct S { char p[0x50]; Layout lay; char padB0[0xEDC]; char seq[0x10]; int f9C, fA0, fA4, fA8, fAC, fB0; int fB4[4]; };
extern "C" {
extern const char StatusMenu_UpdateClose_method[1];
int MenuInput_IsCrossPressed(int);
int MenuInput_IsLPressed(int);
int MenuInput_IsRPressed(int);
int MenuInput_IsSquarePressed(int);
int MenuInput_IsLeftRightShoulderPressed(int);
int Layout_GetFrame(Layout *);
int Layout_IsMotionStop(Layout *);
void Layout_PlayMotion(Layout *, int, int, int);
void StatusMenu_SetPhase(void *, int);
void StatusMenu_SetState(void *, const char *, int);
void MenuInput_SelectUpDown(void *, int, int, int);
int Se_Play(int);
void StatusMenu_UpdateMain(S *s)
{
    switch (s->f9C) {
    case 0:
        if (MenuInput_IsCrossPressed(0)) {
            bool ok = 0;
            if (s->fA4 == 0)
                ok = 1;
            else if (s->fA4 == 1) {
                if (s->fAC == 1) {
                    s->fAC = 0;
                    Layout_PlayMotion(&s->lay, 2, 0, 0);
                    StatusMenu_SetPhase(s->seq, 1);
                } else
                    ok = 1;
            }
            if (ok == 1) {
                Se_Play(5);
                StatusMenu_SetState(s->seq, StatusMenu_UpdateClose_method, 0);
            } else
                Se_Play(5);
        } else if (MenuInput_IsLPressed(0) || MenuInput_IsRPressed(0)) {
            if (s->fAC == 0) {
                if (s->fA4 == 0) {
                    Layout_PlayMotion(&s->lay, 0, 0, 0);
                    s->fA4 = 1;
                } else if (s->fA4 == 1) {
                    Layout_PlayMotion(&s->lay, 3, 0, 0);
                    s->fA4 = 0;
                }
                StatusMenu_SetPhase(s->seq, 1);
                Se_Play(0x2D);
            }
        } else if (MenuInput_IsSquarePressed(0)) {
            if (s->fA4 == 1) {
                bool ok = 0;
                if (s->fAC == 0) {
                    s->fAC = 1;
                    Layout_PlayMotion(&s->lay, 1, 0, 0);
                    ok = 1;
                } else if (s->fAC == 1) {
                    s->fAC = 0;
                    Layout_PlayMotion(&s->lay, 2, 0, 0);
                    ok = 1;
                }
                if (ok) {
                    StatusMenu_SetPhase(s->seq, 1);
                    Se_Play(0xF);
                }
            }
        } else if (s->fA4 == 1 && s->fAC == 1) {
            if (MenuInput_IsLeftRightShoulderPressed(0)) {
                if (s->fB4[0] < 5) {
                    Se_Play(2);
                    s->fB0 = s->fB0 == 0;
                }
            } else
                MenuInput_SelectUpDown(s->fB4, 5, 0, 1);
        }
        break;
    case 1:
        if (Layout_GetFrame(&s->lay) == 10 && s->fA4 != s->fA8) {
            if (s->fA8 == 0)
                s->fA8 = 1;
            else if (s->fA8 == 1)
                s->fA8 = 0;
        }
        if (Layout_IsMotionStop(&s->lay))
            StatusMenu_SetPhase(s->seq, 0);
        break;
    }
}
}
