#include "game/scroll_bar.h"
#include "game/scroll_bar_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void ScrollBar_ScrollUp(ScrollBar *bar, int arg1)
{
    float temp_f13;

    temp_f13 = bar->current.offset - ((float)arg1 * bar->current.step);
    bar->current.offset = temp_f13;
    if (temp_f13 < 0.0f) {
        bar->current.offset = 0.0f;
    }
}

#ifdef __cplusplus
}
#endif
