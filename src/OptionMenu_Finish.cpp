#include "game/option_menu.h"
#include "game/option_menu_funcs.h"

struct V {
    unsigned char v;
    bool f;
};

void OptionMenu_Finish(OptionMenu *menu)
{
    struct V t;
    t.v = menu->params.started;
    t.f = true;
    OptionMenu_SetParam(((char *)&menu->state), (const OptionMenuParams *)&t);
}
