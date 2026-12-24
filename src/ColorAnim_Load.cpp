#include "game/funcs.h"
#include "game/color_anim.h"
extern "C" void ColorAnim_Relocate(ColorAnim *);

extern "C" void ColorAnim_Load(ColorAnim *r, void *src)
{
    r->data = File_Load(src, 0, 0, -1, 0, 0);
    ColorAnim_Relocate(r);
}
