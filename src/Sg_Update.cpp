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
extern "C" {
void MenuIndicator_Update(void *);

void Sg_Update(Sg *sg)
{
    Sg_CallState(((char *)&sg->state), sg);
    FadeRect_Update((Rect *)&sg->fade);
    Layout_Update(&sg->layout);
    Layout_Update(&sg->layoutB0);
    Layout_Update(&sg->layout110);
    Layout_Update(&sg->profileBarLayout);
    MenuIndicator_Update(((char *)&sg->indicator));
    if (sg->mode == 1) {
        Layout_Update(&sg->profileLayout);
        SgParams st = sg->params;
        if (st.textPage >= 0) {
            int h = TextField_CalcHeight((int)((char *)sg + st.textPage * 0x800 + 0xDD0), 0x1C) - 7;
            if (h < 0)
                h = 0;
            int r = MenuInput_SelectUpDown(&st.scroll, h, 0, 0);
            if (r) {
                Sg_SetParam(((char *)&sg->state), &st);
                if (r == 1)
                    ScrollBar_ScrollUp(&sg->scrollBar, 1);
                else if (r == 2)
                    ScrollBar_ScrollDown(&sg->scrollBar, 1);
            }
        }
    }
    SgAsset_Update(&sg->asset);
    SgParams st2 = g_Sg->params;
    if (st2.finished == 1)
        Sg_Close();
}
}
