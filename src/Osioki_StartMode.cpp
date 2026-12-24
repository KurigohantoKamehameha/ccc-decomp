#include "game/layout.h"
#include "game/osioki.h"
extern "C" {
extern const char s_bg_00[1];
extern const char *g_LayoutHidden;
void Layout_ShowPartNamed(void *, const char *, int);
void Layout_SetFlags(void *, const char *);
void Layout_ClearFlags(void *, const char *);
void Layout_PlayMotion(void *, int, int, int);
void Osioki_SetPhase(void *, int);
void Osioki_SetParam(void *, const OsiokiParams *);
int Osioki_IsValidMode(int);
int Se_Play(int);
void Osioki_PlayMotion12(Osioki *);
void Osioki_ShowOneChoice(Osioki *);
void Osioki_ShowTwoChoices(Osioki *);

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
    Osioki_SetParam(seq, &info);
    Osioki_SetPhase(seq, 0);
    osioki->mode = kind;
    osioki->modeStep = modeStep;
    osioki->f340 = 0;
    osioki->f924 = b;
    osioki->f928 = c;
    switch (kind) {
    case 0: {
        Layout *l = (Layout *)((char *)&osioki->startLayout);
        Layout_ClearFlags(l, g_LayoutHidden);
        Layout_PlayMotion(l, 15, 0, 0);
        Layout_ShowPartNamed(((char *)&osioki->selectLayout), s_bg_00, 0);
        Layout_PlayMotion(((char *)&osioki->sgLayout), 5, 0, 0);
        Se_Play(0x224);
        Osioki_PlayMotion12(osioki);
        break;
    }
    case 1:
        Layout_SetFlags(((char *)&osioki->filterLayout), g_LayoutHidden);
        Layout_PlayMotion(((char *)&osioki->sgLayout), 2, 0, 0);
        break;
    case 2:
        Layout_SetFlags(((char *)&osioki->filterLayout), g_LayoutHidden);
        Layout_PlayMotion(((char *)&osioki->sgLayout), 3, 0, 0);
        break;
    case 3:
        Layout_SetFlags(((char *)&osioki->filterLayout), g_LayoutHidden);
        Layout_PlayMotion(((char *)&osioki->sgLayout), 4, 0, 0);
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
        Layout_SetFlags(((char *)&osioki->filterLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&osioki->selectLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&osioki->cursorLayout), g_LayoutHidden);
        Layout *l = (Layout *)((char *)&osioki->charaLayout);
        Layout_ClearFlags(l, g_LayoutHidden);
        Layout_PlayMotion(l, 7, 0, 0);
        break;
    }
    case 10: {
        Layout_SetFlags(((char *)&osioki->filterLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&osioki->selectLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&osioki->cursorLayout), g_LayoutHidden);
        Layout *l = (Layout *)((char *)&osioki->charaLayout);
        Layout_ClearFlags(l, g_LayoutHidden);
        Layout_PlayMotion(l, 8, 0, 0);
        break;
    }
    case 11: {
        Layout_SetFlags(((char *)&osioki->filterLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&osioki->selectLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&osioki->cursorLayout), g_LayoutHidden);
        Layout *l = (Layout *)((char *)&osioki->charaLayout);
        Layout_ClearFlags(l, g_LayoutHidden);
        Layout_PlayMotion(l, 16, 0, 0);
        break;
    }
    case 12: {
        Layout_SetFlags(((char *)&osioki->filterLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&osioki->selectLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&osioki->cursorLayout), g_LayoutHidden);
        Layout *l = (Layout *)((char *)&osioki->charaLayout);
        Layout_ClearFlags(l, g_LayoutHidden);
        Layout_PlayMotion(l, 9, 0, 0);
        break;
    }
    }
}
}
