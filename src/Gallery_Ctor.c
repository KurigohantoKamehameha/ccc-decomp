#include "game/screen_state.h"
#include "game/layout.h"
#include "game/gallery_screen.h"
#include "game/file_buf_funcs.h"
#include "game/gallery_funcs.h"
#include "game/gallery_tex_list_funcs.h"
#include "game/layout_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/gallery_globals.h"

extern const ScreenStateFunc Gallery_LoadPack_method;
unsigned int *GalleryState_Ctor(unsigned int *param_1);

int Gallery_Ctor(GalleryScreen *screen)
{
    Task_Ctor(screen, 0);
    screen->vtable = &Gallery_vtable;
    Layout_Init((Layout *)((char *)&screen->layout));
    Surface_Ctor((char *)&screen->image);
    GalleryState_Ctor((char *)&screen->state);
    Layout_Ctor((Layout *)((char *)&screen->indicator));
    screen->f1A0 = 0;
    GalleryTexList_Ctor((char *)screen->textures);
    FileBuf_Ctor((char *)&screen->text);
    screen->voiceId = 0xffffffff;
    screen->delay = 0;
    Task_AddChild(g_RootTask, screen);
    Task_SetPriority(screen, 7);
    Gallery_SetState((char *)&screen->state, Gallery_LoadPack_method, 0);
    LoadScreen_SetMode(1);
    return screen;
}
