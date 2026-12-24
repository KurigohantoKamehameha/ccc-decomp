#include "game/layout.h"
#include "game/osioki.h"
#include "game/layout_funcs.h"
#include "game/osioki_funcs.h"
#include "game/se_funcs.h"
extern "C" {
extern const char s_bg_00[1];
extern const char *g_LayoutHidden;

void Osioki_StartMode(Osioki *osioki, int kind, int modeStep, int b, int c, int arg5, int arg6)
{
    if (!Osioki_IsValidMode(kind))
        return;
    OsiokiParams info = osioki->params;
    if (!info.ready)
        return;
    info.cursor = 0;
    info.ready = 0;
    char *seq = ((char *)&osioki->state);
    Osioki_SetParam((OsiokiProperty *)seq, (const OsiokiValue *)&info);
    Osioki_SetPhase((ScreenState *)seq, 0);
    osioki->mode = kind;
    osioki->modeStep = modeStep;
    osioki->f340 = 0;
    osioki->f924 = b;
    osioki->f928 = c;
    switch (kind) {
    case 0: {
        Layout *l = (Layout *)((char *)&osioki->startLayout);
        Layout_ClearFlags(l, (unsigned int)g_LayoutHidden);
        Layout_PlayMotion(l, 15, 0, 0);
        Layout_ShowPartNamed(&osioki->selectLayout, s_bg_00, 0);
        Layout_PlayMotion(&osioki->sgLayout, 5, 0, 0);
        Se_Play(0x224);
        Osioki_PlayMotion12(osioki);
        break;
    }
    case 1:
        Layout_SetFlags(&osioki->filterLayout, (unsigned int)g_LayoutHidden);
        Layout_PlayMotion(&osioki->sgLayout, 2, 0, 0);
        break;
    case 2:
        Layout_SetFlags(&osioki->filterLayout, (unsigned int)g_LayoutHidden);
        Layout_PlayMotion(&osioki->sgLayout, 3, 0, 0);
        break;
    case 3:
        Layout_SetFlags(&osioki->filterLayout, (unsigned int)g_LayoutHidden);
        Layout_PlayMotion(&osioki->sgLayout, 4, 0, 0);
        break;
    case 4:
        Osioki_ShowOneChoice(osioki);
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 13:
    case 14:
        if (osioki->modeStep == 0)
            Osioki_ShowTwoChoices(osioki);
        else
            Osioki_ShowOneChoice(osioki);
        break;
    case 9: {
        Layout_SetFlags(&osioki->filterLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->selectLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->cursorLayout, (unsigned int)g_LayoutHidden);
        Layout *l = (Layout *)((char *)&osioki->charaLayout);
        Layout_ClearFlags(l, (unsigned int)g_LayoutHidden);
        Layout_PlayMotion(l, 7, 0, 0);
        break;
    }
    case 10: {
        Layout_SetFlags(&osioki->filterLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->selectLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->cursorLayout, (unsigned int)g_LayoutHidden);
        Layout *l = (Layout *)((char *)&osioki->charaLayout);
        Layout_ClearFlags(l, (unsigned int)g_LayoutHidden);
        Layout_PlayMotion(l, 8, 0, 0);
        break;
    }
    case 11: {
        Layout_SetFlags(&osioki->filterLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->selectLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->cursorLayout, (unsigned int)g_LayoutHidden);
        Layout *l = (Layout *)((char *)&osioki->charaLayout);
        Layout_ClearFlags(l, (unsigned int)g_LayoutHidden);
        Layout_PlayMotion(l, 16, 0, 0);
        break;
    }
    case 12: {
        Layout_SetFlags(&osioki->filterLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->selectLayout, (unsigned int)g_LayoutHidden);
        Layout_SetFlags(&osioki->cursorLayout, (unsigned int)g_LayoutHidden);
        Layout *l = (Layout *)((char *)&osioki->charaLayout);
        Layout_ClearFlags(l, (unsigned int)g_LayoutHidden);
        Layout_PlayMotion(l, 9, 0, 0);
        break;
    }
    }
}
}
