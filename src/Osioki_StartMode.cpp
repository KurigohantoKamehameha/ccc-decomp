#include "game/layout.h"
#include "game/osioki.h"
extern "C" {
extern const char s_bg_00[1];
extern const char *g_LayoutHidden;
void Layout_ShowPartNamed(void *, const char *, int); void Layout_SetFlags(void *, const char *); void Layout_ClearFlags(void *, const char *); void Layout_PlayMotion(void *, int, int, int);
void Osioki_SetPhase(void *, int); void Osioki_SetParam(void *, const OsiokiParams *); int Osioki_IsValidMode(int); int Se_Play(int); void Osioki_PlayMotion12(Osioki *); void Osioki_ShowOneChoice(Osioki *); void Osioki_ShowTwoChoices(Osioki *);
void Osioki_StartMode(Osioki *s, int kind, int a, int b, int c)
{
    if (!Osioki_IsValidMode(kind)) return;
    OsiokiParams info = s->params;
    if (!info.f8) return;
    info.cursor = 0;
    info.f8 = 0;
    char *seq = ((char *)&s->state);
    Osioki_SetParam(seq, &info);
    Osioki_SetPhase(seq, 0);
    s->mode = kind;
    s->modeStep = a;
    s->f340 = 0;
    s->f924 = b;
    s->f928 = c;
    switch (kind) {
    case 0: {
        Layout *l = (Layout *)((char *)&s->startLayout);
        Layout_ClearFlags(l, g_LayoutHidden);
        Layout_PlayMotion(l, 15, 0, 0);
        Layout_ShowPartNamed(((char *)&s->selectLayout), s_bg_00, 0);
        Layout_PlayMotion(((char *)&s->sgLayout), 5, 0, 0);
        Se_Play(0x224);
        Osioki_PlayMotion12(s);
        break;
    }
    case 1:
        Layout_SetFlags(((char *)&s->filterLayout), g_LayoutHidden);
        Layout_PlayMotion(((char *)&s->sgLayout), 2, 0, 0);
        break;
    case 2:
        Layout_SetFlags(((char *)&s->filterLayout), g_LayoutHidden);
        Layout_PlayMotion(((char *)&s->sgLayout), 3, 0, 0);
        break;
    case 3:
        Layout_SetFlags(((char *)&s->filterLayout), g_LayoutHidden);
        Layout_PlayMotion(((char *)&s->sgLayout), 4, 0, 0);
        break;
    case 4:
        Osioki_ShowOneChoice(s);
        break;
    case 5: case 6: case 7: case 8: case 13: case 14:
        if (s->modeStep == 0) Osioki_ShowTwoChoices(s);
        else Osioki_ShowOneChoice(s);
        break;
    case 9: {
        Layout_SetFlags(((char *)&s->filterLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&s->selectLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&s->cursorLayout), g_LayoutHidden);
        Layout *l = (Layout *)((char *)&s->charaLayout);
        Layout_ClearFlags(l, g_LayoutHidden);
        Layout_PlayMotion(l, 7, 0, 0);
        break;
    }
    case 10: {
        Layout_SetFlags(((char *)&s->filterLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&s->selectLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&s->cursorLayout), g_LayoutHidden);
        Layout *l = (Layout *)((char *)&s->charaLayout);
        Layout_ClearFlags(l, g_LayoutHidden);
        Layout_PlayMotion(l, 8, 0, 0);
        break;
    }
    case 11: {
        Layout_SetFlags(((char *)&s->filterLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&s->selectLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&s->cursorLayout), g_LayoutHidden);
        Layout *l = (Layout *)((char *)&s->charaLayout);
        Layout_ClearFlags(l, g_LayoutHidden);
        Layout_PlayMotion(l, 16, 0, 0);
        break;
    }
    case 12: {
        Layout_SetFlags(((char *)&s->filterLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&s->selectLayout), g_LayoutHidden);
        Layout_SetFlags(((char *)&s->cursorLayout), g_LayoutHidden);
        Layout *l = (Layout *)((char *)&s->charaLayout);
        Layout_ClearFlags(l, g_LayoutHidden);
        Layout_PlayMotion(l, 9, 0, 0);
        break;
    }
    }
}
}
