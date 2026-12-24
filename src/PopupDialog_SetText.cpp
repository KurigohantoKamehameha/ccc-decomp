#include "game/layout.h"
#include "game/popup_dialog.h"

extern "C" {
extern int g_GameState;
extern int g_LayoutHidden;
extern const char s_shar_32x32_00_2[1], s_shar_32x32_01_2[1], s_shar_32x32_02_2[1], s_shar_32x32_03[1],
    s_shar_32x32_04[1], s_shar_32x32_05[1], s_shar_csr_00[1];
extern void Layout_Setup(Layout *, int, int, int, int, int);
extern void Layout_SetPartNamed(Layout *, const char *, int);
extern void Layout_ShowPartNamed(Layout *, const char *, int);
extern void MenuIndicator_Init(void *);
extern void Layout_ClearFlags(Layout *, int);
extern void Layout_SetFlags(Layout *, int);

void PopupDialog_SetText(PopupDialog *dialog, const char *item, int index)
{
    if (item && index >= 0 && index < 6) {
        dialog->messages[index] = (char *)item;
        if (!dialog->state) {
            Layout_Setup(&dialog->layout, 0x41E, 0x41E, -1, 0, 0);
            Layout_SetPartNamed(&dialog->layout, s_shar_32x32_00_2, 0x134000C);
            Layout_SetPartNamed(&dialog->layout, s_shar_32x32_01_2, 0x1340056);
            Layout_SetPartNamed(&dialog->layout, s_shar_32x32_02_2, 0x134000C);
            Layout_SetPartNamed(&dialog->layout, s_shar_32x32_03, 0x134000C);
            Layout_SetPartNamed(&dialog->layout, s_shar_32x32_04, 0x1340056);
            Layout_SetPartNamed(&dialog->layout, s_shar_32x32_05, 0x134000C);
            Layout_ShowPartNamed(&dialog->layout, s_shar_csr_00, 0);
            if (dialog->mode == 3 || dialog->mode == 4 || dialog->mode == 5 || dialog->mode == 6)
                MenuIndicator_Init(&dialog->indicator);
            dialog->motionStarted = 0;
            dialog->state = 1;
            dialog->choice = dialog->mode == 3 || dialog->mode == 5 ? 0 : 1;
            dialog->fade = 0.05f;
            if (!dialog->noPause)
                g_GameState = 1;
        }
        if (dialog->mode == 3 || dialog->mode == 4 || dialog->mode == 5 || dialog->mode == 6)
            Layout_ClearFlags(&dialog->indicator, g_LayoutHidden);
        else
            Layout_SetFlags(&dialog->indicator, g_LayoutHidden);
    }
}
}
