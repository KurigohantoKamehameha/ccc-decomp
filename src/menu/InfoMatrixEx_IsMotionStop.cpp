#include "game/layout.h"
#include "game/info_matrix.h"
#include "game/info_matrix_ex_funcs.h"
#include "game/layout_globals.h"
extern "C" {
bool Layout_IsMotionStop(Layout *);
void Layout_ClearFlags(Layout *, int);
void Layout_PlayMotion(Layout *, int, unsigned char, unsigned char);
bool Layout_IsMotionStopAt(Layout *, int);
}

bool InfoMatrixEx_IsMotionStop(InfoMatrix *matrix, int step)
{
    switch (step) {
    case 0:
        if (Layout_IsMotionStop(&matrix->mainLayout)) {
            Layout_ClearFlags(&matrix->tabLayout, g_LayoutHidden);
            Layout_PlayMotion(&matrix->tabLayout, 6, 0, 0);
        }
        if (Layout_IsMotionStopAt(&matrix->tabLayout, 6))
            return true;
        break;
    case 1:
        if (Layout_IsMotionStopAt(&matrix->mainLayout, 3) && Layout_IsMotionStopAt(&matrix->tabLayout, 1))
            return true;
        break;
    case 2:
        if (matrix->openedFromGame == 0) {
            if (Layout_IsMotionStopAt(&matrix->mainLayout, 2) && Layout_IsMotionStopAt(&matrix->layout, 2) &&
                Layout_IsMotionStopAt(&matrix->tabLayout, 8))
                return true;
        } else {
            if (Layout_IsMotionStopAt(&matrix->mainLayout, 1) && Layout_IsMotionStopAt(&matrix->layout, 3) &&
                Layout_IsMotionStopAt(&matrix->tabLayout, 9))
                return true;
        }
        break;
    case 3:
        return Layout_IsMotionStopAt(&matrix->tabLayout, 2);
    case 4:
        return Layout_IsMotionStopAt(&matrix->tabLayout, 4);
    case 5:
        return Layout_IsMotionStopAt(&matrix->tabLayout, 7);
    case 6:
        if (Layout_IsMotionStopAt(&matrix->tabLayout, 12))
            Layout_PlayMotion(&matrix->tabLayout, 5, 1, 0);
        else
            return Layout_IsMotionStopAt(&matrix->tabLayout, 5);
    case 7:
        if (Layout_IsMotionStopAt(&matrix->tabLayout, 11))
            Layout_PlayMotion(&matrix->tabLayout, 5, 1, 0);
        else
            return Layout_IsMotionStopAt(&matrix->tabLayout, 5);
    case 8:
        if (!(Layout_IsMotionStopAt(&matrix->tabLayout, 10)))
            return Layout_IsMotionStopAt(&matrix->tabLayout, 5);
        Layout_PlayMotion(&matrix->tabLayout, 5, 1, 0);
        break;
    case 9:
        return Layout_IsMotionStop(&matrix->tabLayout);
    case 10:
        return Layout_IsMotionStop(&matrix->tabLayout);
    case 11:
        return Layout_IsMotionStop(&matrix->tabLayout);
    case 12:
        return Layout_IsMotionStop(&matrix->tabLayout);
    case 13:
        return Layout_IsMotionStop(&matrix->tabLayout);
    }
    return false;
}
