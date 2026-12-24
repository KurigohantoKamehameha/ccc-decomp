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
void InfoMatrix_UpdateCharaPanel(InfoMatrix *s)
{
    int *cur = &s->params.chara;
    if (s->charaPanelState == 1) {
        Layout_ClearFlags(&s->layout, g_LayoutHidden);
        Layout_PlayMotion(&s->layout, 2, 0, 0);
        s->charaPanelState = 2;
        bool on = InfoMatrix_GetCharaName(s, *cur) != 0;
        for (unsigned int i = 0; i < 2; i++)
            Layout_ShowPartNamed(&s->layout, g_InfoMatrixPanelParts[i], on);
    }
    if (Layout_IsMotionStopAt(&s->layout, 2) && s->charaPanelState == 2) {
        s->charaPanelState = 3;
    } else if (s->charaPanelState == 3) {
        InfoMatPop_IndexToId(*cur);
        if (InfoMatrix_IsCharaKnown(s, *cur))
            s->charaPanelState = 4;
    } else if (s->charaPanelState == 4) {
        InfoMatrix_UpdateLevel(s);
        s->charaPanelState = 5;
        Layout_PlayMotion(&s->layout, 1, 1, 0);
        Layout_ClearFlags(&s->layout, g_LayoutHidden);
        bool on = InfoMatrix_GetCharaName(s, *cur) != 0;
        for (unsigned int i = 0; i < 4; i++)
            Layout_ShowPartNamed(&s->layout, g_InfoMatrixPanelLevelParts[i], on);
        int id = *cur;
        int image = -1;
        InfoMatrix_GetCharaTexture(s, id, &image);
        if (!InfoMatrix_IsCharaKnown(s, id))
            image = -1;
        InfoMatrixEx_SetCharacterImage(s, image);
    } else if (Layout_IsMotionStopAt(&s->layout, 1) && s->charaPanelState == 5) {
        s->charaPanelState = 0;
    }
}
}
