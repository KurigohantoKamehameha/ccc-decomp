#include "game/layout_funcs.h"
#include "game/layout.h"
#include "game/save.h"
#include "game/sg_pack_funcs.h"
#include "game/main_menu_packs_funcs.h"
#include "game/main_menu_funcs.h"

extern "C" {

extern const char *g_MainMenuDigitImages[10];
extern const char s_main_no_00_01[1], s_main_no_00_00[1];

void MainMenu_UpdateDigits(unsigned char *screen)
{
    MainMenu_CallState(screen + 0x4B4, screen);
    Layout_Update((Layout *)(screen + 0x180));
    MainMenu_UpdateWidgets((Layout *)screen);
    if (screen[0x49C] == 1) {
        short *stats = ((short *)&g_Save.masterId);
        int value = stats[1];
        Layout *layout = (Layout *)(screen + 0x120);
        int part = Layout_FindPart(layout, s_main_no_00_01);
        int tens = value / 10;
        if (tens < 0)
            tens = 0;
        else if (tens >= 10)
            tens = 9;
        Layout_SetPart(layout, part, (int)g_MainMenuDigitImages[tens]);
        if (!tens) {
            LayoutColor dim;
            dim.rgba[3] = 150;
            Layout_MulPartAlpha(layout, part, dim);
        } else {
            LayoutColor opaque;
            opaque.rgba[3] = 255;
            Layout_MulPartAlpha(layout, part, opaque);
        }
        Layout_SetPartNamed(layout, s_main_no_00_00, (int)(g_MainMenuDigitImages[value % 10]));
    }
    MainMenuPacks_Update();
    SgPack_Update();
}
}
