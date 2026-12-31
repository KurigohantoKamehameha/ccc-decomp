#include "game/addr.h"
#include "game/layout.h"
#include "game/sg.h"
#include "game/text_field_funcs.h"
#include "game/sg_asset_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/sg_funcs.h"
#include "game/layout_funcs.h"
#include "game/sg_globals.h"
#include "game/menu_indicator_funcs.h"
extern "C" {
void Sg_Update(Sg *sg)
{
    Sg_CallState(&sg->state, sg);
    FadeRect_Update((Rect *)&sg->fade);
    Layout_Update(&sg->layout);
    Layout_Update(&sg->layoutB0);
    Layout_Update(&sg->layout110);
    Layout_Update(&sg->profileBarLayout);
    MenuIndicator_Update(&sg->indicator);
    if (sg->mode == 1) {
        Layout_Update(&sg->profileLayout);
        SgParams params = sg->params;
        if (params.textPage >= 0) {
            int lastLine = TextField_CalcHeight((Addr)((char *)sg + params.textPage * 0x800 + 0xDD0), 0x1C) - 7;
            if (lastLine < 0)
                lastLine = 0;
            int direction = MenuInput_SelectUpDown(&params.scroll, lastLine, 0, 0);
            if (direction) {
                Sg_SetParam(&sg->state, &params);
                if (direction == 1)
                    ScrollBar_ScrollUp(&sg->scrollBar, 1);
                else if (direction == 2)
                    ScrollBar_ScrollDown(&sg->scrollBar, 1);
            }
        }
    }
    SgAsset_Update(&sg->asset);
    SgParams current = g_Sg->params;
    if (current.finished == 1)
        Sg_Close();
}
}
