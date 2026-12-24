#include "game/layout.h"
#include "game/info_matrix.h"

struct Sub {
    int chara;
};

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

inline void Play(Layout *l, int m)
{
    Layout_PlayMotion(l, m, 1, 0);
}

extern "C" void InfoMatrix_PlayPanelMotion(InfoMatrix *matrix, int step)
{
    switch (step) {
    case 0: {
        Play(&matrix->mainLayout, 0);
        Layout_SetFlags(&matrix->tabLayout, g_LayoutHidden);
        Layout_SetFlags(&matrix->layout, g_LayoutHidden);
        Layout_SetPartNamed(&matrix->mainLayout, s_main_bg, 0x134000B);
        Sub *b = ((Sub *)&matrix->params);
        int img = -1;
        InfoMatrix_GetCharaTexture(matrix, b->chara, &img);
        InfoMatrixEx_SetCharacterImage(matrix, img);
        matrix->charaPanelState = 3;
        InfoMatrix_UpdateCharaPanel(matrix);
        break;
    }
    case 1: {
        Play(&matrix->mainLayout, 3);
        Play(&matrix->tabLayout, 1);
        Layout_SetPartNamed(&matrix->mainLayout, s_main_bg, 0x134000B);
        int img = -1;
        InfoMatrix_GetCharaTexture(matrix, 0, &img);
        InfoMatrixEx_SetCharacterImage(matrix, img);
        matrix->charaPanelState = 3;
        InfoMatrix_UpdateCharaPanel(matrix);
        break;
    }
    case 2: {
        Sub *b = ((Sub *)&matrix->params);
        int id = b->chara;
        int img = -1;
        InfoMatrix_GetCharaTexture(matrix, id, &img);
        if (!InfoMatrix_IsCharaKnown(matrix, id))
            img = -1;
        InfoMatrixEx_SetCharacterImage(matrix, img);
        if (matrix->openedFromGame == 0) {
            Play(&matrix->mainLayout, 2);
            Play(&matrix->layout, 2);
            Play(&matrix->tabLayout, 8);
        } else {
            Play(&matrix->mainLayout, 1);
            Play(&matrix->layout, 3);
            Play(&matrix->tabLayout, 9);
        }
        break;
    }
    case 3:
        Play(&matrix->tabLayout, 2);
        break;
    case 4:
        Play(&matrix->tabLayout, 4);
        break;
    case 5:
        Play(&matrix->tabLayout, 7);
        break;
    case 6:
        Play(&matrix->tabLayout, 12);
        break;
    case 7:
        Play(&matrix->tabLayout, 11);
        break;
    case 8:
        Play(&matrix->tabLayout, 10);
        break;
    case 9:
        Play(&matrix->tabLayout, 4);
        break;
    case 10:
        Play(&matrix->tabLayout, 4);
        break;
    case 11:
        Play(&matrix->tabLayout, 3);
        break;
    case 12:
        Play(&matrix->tabLayout, 3);
        break;
    case 13:
        Play(&matrix->tabLayout, 7);
        break;
    }
}
