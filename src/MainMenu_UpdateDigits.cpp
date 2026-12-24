#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/save.h"

extern "C" {
typedef union Opacity
{
    unsigned int word;

    struct {
        unsigned char : 8;
        unsigned char : 8;
        unsigned char : 8;
        unsigned char alpha;
    } channel;
} Opacity;

extern const char *g_MainMenuDigitImages[10];
extern const char s_main_no_00_01[1], s_main_no_00_00[1];
extern void MainMenu_CallState(void *, void *);
extern void Layout_Update(Layout *);
extern void MainMenu_UpdateWidgets(void *);
extern void Layout_MulPartAlpha(Layout *, int, Opacity);
extern void MainMenuPacks_Update(void);
extern void SgPack_Update(void);

void MainMenu_UpdateDigits(unsigned char *screen)
{
    MainMenu_CallState(screen + 0x4B4, screen);
    Layout_Update((Layout *)(screen + 0x180));
    MainMenu_UpdateWidgets(screen);
    if (screen[0x49C] == 1) {
        short *stats = ((short *)&g_Save.masterId);
        int value = stats[1];
        Layout *layout = (Layout *)(screen + 0x120);
        int part = Layout_FindPart(layout, (int)s_main_no_00_01);
        int tens = value / 10;
        if (tens < 0)
            tens = 0;
        else if (tens >= 10)
            tens = 9;
        Layout_SetPart((int)layout, part, (int)g_MainMenuDigitImages[tens]);
        if (!tens) {
            Opacity dim;
            dim.channel.alpha = 150;
            Layout_MulPartAlpha(layout, part, dim);
        } else {
            Opacity opaque;
            opaque.channel.alpha = 255;
            Layout_MulPartAlpha(layout, part, opaque);
        }
        Layout_SetPartNamed(layout, (int)s_main_no_00_00, (int)(g_MainMenuDigitImages[value % 10]));
    }
    MainMenuPacks_Update();
    SgPack_Update();
}
}
