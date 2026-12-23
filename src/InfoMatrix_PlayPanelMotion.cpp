#include "game/layout.h"

struct Sub { int f0; };
struct S { char p0[0x50]; Layout l50; Layout lB0; Layout l110; char pad170[0x10B4]; Sub sub; char p1228[0xE4]; int f130C, f1310; };
extern "C" {
void Layout_PlayMotion(Layout *, int, int, int);
extern int g_LayoutHidden;
void Layout_SetFlags(Layout *, int);
extern const char D_089B6E1C[1];
void Layout_SetPartNamed(Layout *, const char *, int);
void InfoMatrix_GetCharaTexture(S *, int, int *);
void InfoMatrixEx_SetCharacterImage(S *, int);
void InfoMatrix_UpdateCharaPanel(S *);
bool InfoMatrix_IsCharaKnown(S *, int);
}
inline void Play(Layout *l, int m) { Layout_PlayMotion(l, m, 1, 0); }
extern "C" void InfoMatrix_PlayPanelMotion(S *s, int step)
{
    switch (step) {
    case 0: {
        Play(&s->l110, 0);
        Layout_SetFlags(&s->lB0, g_LayoutHidden);
        Layout_SetFlags(&s->l50, g_LayoutHidden);
        Layout_SetPartNamed(&s->l110, D_089B6E1C, 0x134000B);
        Sub *b = &s->sub; int img = -1;
        InfoMatrix_GetCharaTexture(s, b->f0, &img);
        InfoMatrixEx_SetCharacterImage(s, img);
        s->f130C = 3;
        InfoMatrix_UpdateCharaPanel(s);
        break;
    }
    case 1: {
        Play(&s->l110, 3);
        Play(&s->lB0, 1);
        Layout_SetPartNamed(&s->l110, D_089B6E1C, 0x134000B);
        int img = -1;
        InfoMatrix_GetCharaTexture(s, 0, &img);
        InfoMatrixEx_SetCharacterImage(s, img);
        s->f130C = 3;
        InfoMatrix_UpdateCharaPanel(s);
        break;
    }
    case 2: {
        Sub *b = &s->sub;
        int id = b->f0;
        int img = -1;
        InfoMatrix_GetCharaTexture(s, id, &img);
        if (!InfoMatrix_IsCharaKnown(s, id)) img = -1;
        InfoMatrixEx_SetCharacterImage(s, img);
        if (s->f1310 == 0) { Play(&s->l110, 2); Play(&s->l50, 2); Play(&s->lB0, 8); }
        else { Play(&s->l110, 1); Play(&s->l50, 3); Play(&s->lB0, 9); }
        break;
    }
    case 3: Play(&s->lB0, 2); break;
    case 4: Play(&s->lB0, 4); break;
    case 5: Play(&s->lB0, 7); break;
    case 6: Play(&s->lB0, 12); break;
    case 7: Play(&s->lB0, 11); break;
    case 8: Play(&s->lB0, 10); break;
    case 9: Play(&s->lB0, 4); break;
    case 10: Play(&s->lB0, 4); break;
    case 11: Play(&s->lB0, 3); break;
    case 12: Play(&s->lB0, 3); break;
    case 13: Play(&s->lB0, 7); break;
    }
}
