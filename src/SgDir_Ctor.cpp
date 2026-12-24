#include "game/funcs.h"
#include "game/layout.h"
#include "game/panel_surface.h"
#include "game/sg_dir.h"
#include "game/file_buf_funcs.h"
#include "game/surface_funcs.h"
#include "game/sg_dir_state_funcs.h"

extern "C" {
Layout *Layout_Init(Layout *);

extern const char SgDir_vtable[1], SgDir_LoadAssets_method[1];
extern void *g_RootTask;
extern void __vec_new(Surface *, int, unsigned int, void (*)(Surface *));
extern void Task_SetPriority(void *, int);
extern void SgDir_SetState(void *, const char *, int);

SgDir *SgDir_Ctor(SgDir *menu, int selection)
{
    Task_Ctor(menu, 0);
    menu->vtable = (void *)SgDir_vtable;
    Layout_Init(&menu->layout);
    __vec_new(menu->icons, 4, sizeof(Surface), (void (*)(Surface *))Surface_Ctor);
    void *sequence = ((char *)&menu->state);
    SgDirState_Ctor((ScreenState *)sequence);
    FileBuf_Ctor(&menu->text);

    menu->kind = selection;
    menu->finished = 0;
    if (menu->kind < 0) {
        menu->kind = 0;
    } else if (menu->kind >= 3) {
        menu->kind = 2;
    }

    Task_AddChild((int)g_RootTask, (int)menu);
    Task_SetPriority(menu, 7);
    SgDir_SetState(sequence, SgDir_LoadAssets_method, 0);
    return menu;
}
}
