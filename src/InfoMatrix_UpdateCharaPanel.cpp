#include "game/layout.h"
#include "game/info_matrix.h"
extern "C" {
void Layout_ClearFlags(Layout *, int);
void Layout_PlayMotion(Layout *, int, int, int);
void Layout_ShowPartNamed(Layout *, const char *, int);
}
extern "C" {

extern int g_LayoutHidden;
extern const char *g_InfoMatrixPanelParts[2], *g_InfoMatrixPanelLevelParts[4];
int InfoMatrix_GetCharaName(InfoMatrix *, int);
int Layout_IsMotionStopAt(Layout *, int);
void InfoMatPop_IndexToId(int);
int InfoMatrix_IsCharaKnown(InfoMatrix *, int);
void InfoMatrix_UpdateLevel(InfoMatrix *);
void InfoMatrix_GetCharaTexture(InfoMatrix *, int, int *);
void InfoMatrixEx_SetCharacterImage(InfoMatrix *, int);

void InfoMatrix_UpdateCharaPanel(InfoMatrix *matrix)
{
    int *cur = &matrix->params.chara;
    if (matrix->charaPanelState == 1) {
        Layout_ClearFlags(&matrix->layout, g_LayoutHidden);
        Layout_PlayMotion(&matrix->layout, 2, 0, 0);
        matrix->charaPanelState = 2;
        bool on = InfoMatrix_GetCharaName(matrix, *cur) != 0;
        for (unsigned int i = 0; i < 2; i++)
            Layout_ShowPartNamed(&matrix->layout, g_InfoMatrixPanelParts[i], on);
    }
    if (Layout_IsMotionStopAt(&matrix->layout, 2) && matrix->charaPanelState == 2) {
        matrix->charaPanelState = 3;
    } else if (matrix->charaPanelState == 3) {
        InfoMatPop_IndexToId(*cur);
        if (InfoMatrix_IsCharaKnown(matrix, *cur))
            matrix->charaPanelState = 4;
    } else if (matrix->charaPanelState == 4) {
        InfoMatrix_UpdateLevel(matrix);
        matrix->charaPanelState = 5;
        Layout_PlayMotion(&matrix->layout, 1, 1, 0);
        Layout_ClearFlags(&matrix->layout, g_LayoutHidden);
        bool on = InfoMatrix_GetCharaName(matrix, *cur) != 0;
        for (unsigned int i = 0; i < 4; i++)
            Layout_ShowPartNamed(&matrix->layout, g_InfoMatrixPanelLevelParts[i], on);
        int id = *cur;
        int image = -1;
        InfoMatrix_GetCharaTexture(matrix, id, &image);
        if (!InfoMatrix_IsCharaKnown(matrix, id))
            image = -1;
        InfoMatrixEx_SetCharacterImage(matrix, image);
    } else if (Layout_IsMotionStopAt(&matrix->layout, 1) && matrix->charaPanelState == 5) {
        matrix->charaPanelState = 0;
    }
}
}
