#include "game/layout.h"
#include "game/popup_dialog.h"
extern int g_GameState;
extern int g_LayoutHidden;
extern const char s_shar_32x32_00_2[1], s_shar_32x32_01_2[1], s_shar_32x32_02_2[1], s_shar_32x32_03[1], s_shar_32x32_04[1], s_shar_32x32_05[1], s_shar_csr_00[1];
extern void Layout_Setup(Layout *, int, int, int, int, int);
extern void Layout_SetPartNamed(Layout *, const char *, int);
extern void Layout_ShowPartNamed(Layout *, const char *, int);
extern void MenuIndicator_Init(void *);
extern void Layout_ClearFlags(Layout *, int);
extern void Layout_SetFlags(Layout *, int);
void PopupDialog_SetText(PopupDialog *s, void *item, int index)
{
    if (item && index >= 0 && index < 6) {
        s->messages[index] = item;
        if (!s->state) {
            Layout_Setup(&s->layout, 0x41E, 0x41E, -1, 0, 0);
            Layout_SetPartNamed(&s->layout, s_shar_32x32_00_2, 0x134000C);
            Layout_SetPartNamed(&s->layout, s_shar_32x32_01_2, 0x1340056);
            Layout_SetPartNamed(&s->layout, s_shar_32x32_02_2, 0x134000C);
            Layout_SetPartNamed(&s->layout, s_shar_32x32_03, 0x134000C);
            Layout_SetPartNamed(&s->layout, s_shar_32x32_04, 0x1340056);
            Layout_SetPartNamed(&s->layout, s_shar_32x32_05, 0x134000C);
            Layout_ShowPartNamed(&s->layout, s_shar_csr_00, 0);
            if (s->mode == 3 || s->mode == 4 || s->mode == 5 || s->mode == 6)
                MenuIndicator_Init(&s->indicator);
            s->motionStarted = 0;
            s->state = 1;
            s->choice = s->mode == 3 || s->mode == 5 ? 0 : 1;
            s->fade = 0.05f;
            if (!s->noPause)
                g_GameState = 1;
        }
        if (s->mode == 3 || s->mode == 4 || s->mode == 5 || s->mode == 6)
            Layout_ClearFlags(&s->indicator, g_LayoutHidden);
        else
            Layout_SetFlags(&s->indicator, g_LayoutHidden);
    }
}
