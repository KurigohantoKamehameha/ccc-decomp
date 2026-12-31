#include "game/addr.h"
#include "game/unsized.h"
#include "game/flag_funcs.h"
#include "game/info_matrix.h"
#include "game/info_matrix_ex_funcs.h"
#include "game/info_matrix_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/menu_groups.h"
#include "game/surface_funcs.h"

extern "C" {
extern const int g_InfoMatrixIconImages[12];
extern char s_mtx_cha_s[UNSIZED];
}

void InfoMatrixEx_SetCharacterImage(InfoMatrix *matrix, int image)
{
    Layout *layout;

    layout = &matrix->layout;
    if (image < 0) {
        Layout_ShowPartNamed(layout, s_mtx_cha_s, '\0');
    } else {
        Layout_ShowPartNamed(layout, s_mtx_cha_s, '\x01');
        Layout_SetPartNamed(layout, s_mtx_cha_s, image);
    }
}

static inline int ImageIndex(int value, const int &minimum, const unsigned int &maximum)
{
    unsigned int index;
    if (value < minimum) {
        index = minimum;
    } else {
        index = (unsigned int)value > maximum ? maximum : (unsigned int)value;
    }
    return index;
}

void InfoMatrixEx_UpdateIcons(InfoMatrix *matrix)
{
    int *charaPtr = &matrix->params.chara;
    int chara = *charaPtr;
    int i;
    for (i = 0; i < 5; ++i) {
        Surface_SetResource(&matrix->icons[i], 0x134004B);
    }
    if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 16, chara)) {
        int index = ImageIndex(matrix->f1904[0], 0, 11);
        Surface_SetResource(&matrix->icons[0], g_InfoMatrixIconImages[index]);
    }
    if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 17, chara)) {
        int index = ImageIndex(matrix->f1904[1], 0, 11);
        Surface_SetResource(&matrix->icons[1], g_InfoMatrixIconImages[index]);
    }
    if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 18, chara)) {
        int index = ImageIndex(matrix->f1904[2], 0, 11);
        Surface_SetResource(&matrix->icons[2], g_InfoMatrixIconImages[index]);
    }
    if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 19, chara)) {
        int index = ImageIndex(matrix->f1904[3], 0, 11);
        Surface_SetResource(&matrix->icons[3], g_InfoMatrixIconImages[index]);
    }
    if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 20, chara)) {
        int index = ImageIndex(matrix->f1904[4], 0, 11);
        Surface_SetResource(&matrix->icons[4], g_InfoMatrixIconImages[index]);
    }
}

int InfoMatrixEx_GetResourceId(InfoMatrix *matrix, Addr chara)
{
    int isComplete = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 4, chara);
    int isPartial = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 5, chara);
    int image = 0x13D0019;
    if (isComplete || isPartial) {
        switch (chara) {
        case 0:
            image = 0x13D001D;
            break;
        case 1:
            image = 0x13D001E;
            break;
        case 2:
            if (isComplete)
                image = 0x13D001A;
            else if (isPartial)
                image = 0x13D001D;
            break;
        case 3:
            if (isComplete)
                image = 0x13D001F;
            else if (isPartial)
                image = 0x13D001D;
            break;
        case 4:
            image = 0x13D001E;
            break;
        case 5:
            image = 0x13D0020;
            break;
        case 6:
            image = 0x13D001B;
            break;
        case 7:
            image = 0x13D001C;
            break;
        }
    }
    return image;
}

void InfoMatrixEx_UpdateSurface(InfoMatrix *matrix, void *chara)
{
    int resourceId = InfoMatrixEx_GetResourceId(matrix, (Addr)chara);
    Surface_SetResource(&matrix->matrixIcon, resourceId);
}

int InfoMatrixEx_SelectAvailableGroup(MenuGroups *groups, int id, int index)
{
    int i;
    if (id < 0 || id >= 27 || index < 0)
        return 0;
    for (i = 0; i < 16; ++i) {
        if (groups->data.ids[0][i] == id && Flag_Get(groups->enabled[0]) && !Flag_Get(groups->blocked[0])) {
            int selected = 1;
            groups->selected[0] = selected;
            return selected;
        }
        if (groups->data.ids[1][i] == id && Flag_Get(groups->enabled[1]) && !Flag_Get(groups->blocked[1])) {
            int selected = 1;
            groups->selected[1] = selected;
            return selected;
        }
        if (groups->data.ids[2][i] == id && Flag_Get(groups->enabled[2]) && !Flag_Get(groups->blocked[2])) {
            int selected = 1;
            groups->selected[2] = selected;
            return selected;
        }
        if (groups->data.ids[3][i] == id && Flag_Get(groups->enabled[3]) && !Flag_Get(groups->blocked[3])) {
            int selected = 1;
            groups->selected[3] = selected;
            return selected;
        }
        if (groups->data.ids[4][i] == id && Flag_Get(groups->enabled[4]) && !Flag_Get(groups->blocked[4])) {
            int selected = 1;
            groups->selected[4] = selected;
            return selected;
        }
        if (groups->data.ids[5][i] == id && Flag_Get(groups->enabled[5]) && !Flag_Get(groups->blocked[5])) {
            int selected = 1;
            groups->selected[5] = selected;
            return selected;
        }
    }
    return 0;
}

int InfoMatrixEx_HasAvailableGroup(MenuGroups *groups, int id, int index)
{
    int i;
    if (id < 0 || id >= 27 || index < 0)
        return 0;
    for (i = 0; i < 16; ++i) {
        if (groups->data.ids[0][i] == id && Flag_Get(groups->enabled[0]) && !Flag_Get(groups->blocked[0])) {
            return 1;
        }
        if (groups->data.ids[1][i] == id && Flag_Get(groups->enabled[1]) && !Flag_Get(groups->blocked[1])) {
            return 1;
        }
        if (groups->data.ids[2][i] == id && Flag_Get(groups->enabled[2]) && !Flag_Get(groups->blocked[2])) {
            return 1;
        }
        if (groups->data.ids[3][i] == id && Flag_Get(groups->enabled[3]) && !Flag_Get(groups->blocked[3])) {
            return 1;
        }
        if (groups->data.ids[4][i] == id && Flag_Get(groups->enabled[4]) && !Flag_Get(groups->blocked[4])) {
            return 1;
        }
        if (groups->data.ids[5][i] == id && Flag_Get(groups->enabled[5]) && !Flag_Get(groups->blocked[5])) {
            return 1;
        }
    }
    return 0;
}

bool InfoMatrixEx_IsMotionStop(InfoMatrix *matrix, int motion)
{
    switch (motion) {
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
