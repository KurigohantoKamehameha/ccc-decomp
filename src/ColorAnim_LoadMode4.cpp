#include "game/funcs.h"
#include "game/color_anim.h"
extern "C" void ColorAnim_Relocate(ColorAnim *);

extern "C" void ColorAnim_LoadMode4(ColorAnim *r, void *src)
{
    r->data = File_Load(src, 4, 0, -1, 0, 0);
    ColorAnim_Relocate(r);
}
