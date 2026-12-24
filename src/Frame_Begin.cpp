#include "game/psp_funcs.h"
#include "game/frame_funcs.h"
#include "game/gfx_funcs.h"
#include "game/render_queue_funcs.h"

extern "C" int GfxCmd_ResetLists();

int Frame_Begin(void)
{
    RenderQueue_Select(0);
    Gfx_StartList();
    Gfx_ResetState();
    sceGuClear(0x17);
    int r4 = GfxCmd_ResetLists();
    return r4;
}
