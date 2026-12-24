#include "game/funcs.h"
#include "game/layout.h"
#include "game/gallery_screen.h"

extern int Gallery_LoadPack_method;
extern int g_RootTask;
extern int Gallery_vtable;
unsigned int *FileBuf_Ctor(unsigned int *param_1);
unsigned int GalleryTexList_Ctor(unsigned int param_1);
unsigned int Layout_Ctor(Layout *param_1);
void LoadScreen_SetMode(int param_1);
unsigned int *Layout_Init(Layout *param_1);
unsigned int *Surface_Ctor(unsigned int *param_1);
void Task_SetPriority(int param_1, int param_2);
unsigned int *GalleryState_Ctor(unsigned int *param_1);
void Gallery_SetState(unsigned int param_1, unsigned int *param_2, unsigned char param_3);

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
    Gallery_SetState((char *)&screen->state, &Gallery_LoadPack_method, 0);
    LoadScreen_SetMode(1);
    return screen;
}
