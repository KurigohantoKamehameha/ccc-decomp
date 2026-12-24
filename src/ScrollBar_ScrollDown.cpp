#include "game/scroll_bar.h"
#include "game/scroll_bar_funcs.h"

extern "C" {
void ScrollBar_ScrollDown(ScrollBar *bar, int arg1)
{
    float temp_f12;
    float new_var;
    float temp_f13;
    temp_f12 = bar->current.maxOffset;
    temp_f13 = bar->current.offset + (((float)arg1) * bar->current.step);
    bar->current.offset = temp_f13;
    new_var = temp_f13;
    if (!(new_var <= temp_f12)) {
        bar->current.offset = temp_f12;
    }
}
}
