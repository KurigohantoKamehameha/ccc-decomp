#include "game/layout.h"
#include "game/info_matrix.h"
struct Sub { int f0; };

extern "C" {
void Layout_PlayMotion(Layout *, int, int, int);
extern int g_LayoutHidden;
void Layout_SetFlags(Layout *, int);
extern const char s_main_bg[1];
void Layout_SetPartNamed(Layout *, const char *, int);
void InfoMatrix_GetCharaTexture(InfoMatrix *, int, int *);
void InfoMatrixEx_SetCharacterImage(InfoMatrix *, int);
void InfoMatrix_UpdateCharaPanel(InfoMatrix *);
bool InfoMatrix_IsCharaKnown(InfoMatrix *, int);
}
inline void Play(Layout *l, int m) { Layout_PlayMotion(l, m, 1, 0); }
extern "C" void InfoMatrix_PlayPanelMotion(InfoMatrix *s, int step)
{
    switch (step) {
    case 0: {
        Play(&s->mainLayout, 0);
        Layout_SetFlags(&s->tabLayout, g_LayoutHidden);
        Layout_SetFlags(&s->layout, g_LayoutHidden);
        Layout_SetPartNamed(&s->mainLayout, s_main_bg, 0x134000B);
        Sub *b = ((Sub *)&s->params); int img = -1;
        InfoMatrix_GetCharaTexture(s, b->f0, &img);
        InfoMatrixEx_SetCharacterImage(s, img);
        s->charaPanelState = 3;
        InfoMatrix_UpdateCharaPanel(s);
        break;
    }
    case 1: {
        Play(&s->mainLayout, 3);
        Play(&s->tabLayout, 1);
        Layout_SetPartNamed(&s->mainLayout, s_main_bg, 0x134000B);
        int img = -1;
        InfoMatrix_GetCharaTexture(s, 0, &img);
        InfoMatrixEx_SetCharacterImage(s, img);
        s->charaPanelState = 3;
        InfoMatrix_UpdateCharaPanel(s);
        break;
    }
    case 2: {
        Sub *b = ((Sub *)&s->params);
        int id = b->f0;
        int img = -1;
        InfoMatrix_GetCharaTexture(s, id, &img);
        if (!InfoMatrix_IsCharaKnown(s, id)) img = -1;
        InfoMatrixEx_SetCharacterImage(s, img);
        if (s->openedFromGame == 0) { Play(&s->mainLayout, 2); Play(&s->layout, 2); Play(&s->tabLayout, 8); }
        else { Play(&s->mainLayout, 1); Play(&s->layout, 3); Play(&s->tabLayout, 9); }
        break;
    }
    case 3: Play(&s->tabLayout, 2); break;
    case 4: Play(&s->tabLayout, 4); break;
    case 5: Play(&s->tabLayout, 7); break;
    case 6: Play(&s->tabLayout, 12); break;
    case 7: Play(&s->tabLayout, 11); break;
    case 8: Play(&s->tabLayout, 10); break;
    case 9: Play(&s->tabLayout, 4); break;
    case 10: Play(&s->tabLayout, 4); break;
    case 11: Play(&s->tabLayout, 3); break;
    case 12: Play(&s->tabLayout, 3); break;
    case 13: Play(&s->tabLayout, 7); break;
    }
}
