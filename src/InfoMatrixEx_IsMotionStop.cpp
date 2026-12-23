#include "game/layout.h"

struct S { char p0[0x50]; Layout l50; Layout lB0; Layout l110; char pad170[0x11A0]; int f1310; };
extern "C" {
bool Layout_IsMotionStop(Layout *);
void Layout_ClearFlags(Layout *, int);
void Layout_PlayMotion(Layout *, int, int, int);
bool Layout_IsMotionStopAt(Layout *, int);
extern int g_LayoutHidden;
}
extern "C" bool InfoMatrixEx_IsMotionStop(S *s, int step)
{
    switch (step)
    {
    case 0:
        if (Layout_IsMotionStop(&s->l110))
        {
            Layout_ClearFlags(&s->lB0, g_LayoutHidden);
            Layout_PlayMotion(&s->lB0, 6, 0, 0);
        }
        if (Layout_IsMotionStopAt(&s->lB0, 6))
            return true;
        break;
    case 1:
        if (Layout_IsMotionStopAt(&s->l110, 3) && Layout_IsMotionStopAt(&s->lB0, 1))
            return true;
        break;
    case 2:
        if (s->f1310 == 0)
        {
            if (Layout_IsMotionStopAt(&s->l110, 2) && Layout_IsMotionStopAt(&s->l50, 2) && Layout_IsMotionStopAt(&s->lB0, 8))
                return true;
        }
        else
        {
            if (Layout_IsMotionStopAt(&s->l110, 1) && Layout_IsMotionStopAt(&s->l50, 3) && Layout_IsMotionStopAt(&s->lB0, 9))
                return true;
        }
        break;
    case 3:
        return Layout_IsMotionStopAt(&s->lB0, 2);
    case 4:
        return Layout_IsMotionStopAt(&s->lB0, 4);
    case 5:
        return Layout_IsMotionStopAt(&s->lB0, 7);
    case 6:
        if (Layout_IsMotionStopAt(&s->lB0, 12))
            Layout_PlayMotion(&s->lB0, 5, 1, 0);
        else
            return Layout_IsMotionStopAt(&s->lB0, 5);
    case 7:
        if (Layout_IsMotionStopAt(&s->lB0, 11))
            Layout_PlayMotion(&s->lB0, 5, 1, 0);
        else
            return Layout_IsMotionStopAt(&s->lB0, 5);
    case 8:
        if (!(Layout_IsMotionStopAt(&s->lB0, 10)))
            return Layout_IsMotionStopAt(&s->lB0, 5);
        Layout_PlayMotion(&s->lB0, 5, 1, 0);
        break;
    case 9:
        return Layout_IsMotionStop(&s->lB0);
    case 10:
        return Layout_IsMotionStop(&s->lB0);
    case 11:
        return Layout_IsMotionStop(&s->lB0);
    case 12:
        return Layout_IsMotionStop(&s->lB0);
    case 13:
        return Layout_IsMotionStop(&s->lB0);
    }
    return false;
}
