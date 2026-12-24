#include "game/layout.h"
#include "game/info_matrix.h"
extern "C" {
bool Layout_IsMotionStop(Layout *);
void Layout_ClearFlags(Layout *, int);
void Layout_PlayMotion(Layout *, int, int, int);
bool Layout_IsMotionStopAt(Layout *, int);
extern int g_LayoutHidden;
}
extern "C" bool InfoMatrixEx_IsMotionStop(InfoMatrix *s, int step)
{
    switch (step)
    {
    case 0:
        if (Layout_IsMotionStop(&s->layout110))
        {
            Layout_ClearFlags(&s->layoutB0, g_LayoutHidden);
            Layout_PlayMotion(&s->layoutB0, 6, 0, 0);
        }
        if (Layout_IsMotionStopAt(&s->layoutB0, 6))
            return true;
        break;
    case 1:
        if (Layout_IsMotionStopAt(&s->layout110, 3) && Layout_IsMotionStopAt(&s->layoutB0, 1))
            return true;
        break;
    case 2:
        if (s->f1310 == 0)
        {
            if (Layout_IsMotionStopAt(&s->layout110, 2) && Layout_IsMotionStopAt(&s->layout, 2) && Layout_IsMotionStopAt(&s->layoutB0, 8))
                return true;
        }
        else
        {
            if (Layout_IsMotionStopAt(&s->layout110, 1) && Layout_IsMotionStopAt(&s->layout, 3) && Layout_IsMotionStopAt(&s->layoutB0, 9))
                return true;
        }
        break;
    case 3:
        return Layout_IsMotionStopAt(&s->layoutB0, 2);
    case 4:
        return Layout_IsMotionStopAt(&s->layoutB0, 4);
    case 5:
        return Layout_IsMotionStopAt(&s->layoutB0, 7);
    case 6:
        if (Layout_IsMotionStopAt(&s->layoutB0, 12))
            Layout_PlayMotion(&s->layoutB0, 5, 1, 0);
        else
            return Layout_IsMotionStopAt(&s->layoutB0, 5);
    case 7:
        if (Layout_IsMotionStopAt(&s->layoutB0, 11))
            Layout_PlayMotion(&s->layoutB0, 5, 1, 0);
        else
            return Layout_IsMotionStopAt(&s->layoutB0, 5);
    case 8:
        if (!(Layout_IsMotionStopAt(&s->layoutB0, 10)))
            return Layout_IsMotionStopAt(&s->layoutB0, 5);
        Layout_PlayMotion(&s->layoutB0, 5, 1, 0);
        break;
    case 9:
        return Layout_IsMotionStop(&s->layoutB0);
    case 10:
        return Layout_IsMotionStop(&s->layoutB0);
    case 11:
        return Layout_IsMotionStop(&s->layoutB0);
    case 12:
        return Layout_IsMotionStop(&s->layoutB0);
    case 13:
        return Layout_IsMotionStop(&s->layoutB0);
    }
    return false;
}
