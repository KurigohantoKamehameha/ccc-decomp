#include "game/common_ui_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/layout_script_funcs.h"
#include "game/layout_funcs.h"

extern "C" const char s_noiz[];

void CommonUi_ShowNoise(unsigned char c)
{
    LayoutScript_ShowPartNamed((Layout *)LayoutRes_Get(0x20, 1), (int)s_noiz, c);
}
