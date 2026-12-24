#include "game/funcs.h"
#include "game/layout.h"
#include "game/panel_surface.h"
#include "game/info_mat_pop.h"

extern "C" {
Layout *Layout_Init(Layout *);

extern const char InfoMatPop_vtable[1], InfoMatPop_UpdateOpen_method[1];
extern void *g_RootTask;
extern void Surface_Ctor(Surface *);
extern void __vec_new(Surface *, int, unsigned int, void (*)(Surface *));
extern void InfoMatPopState_Ctor(void *);
extern void FileBuf_Ctor(void *);
extern void Task_SetPriority(void *, int);
extern void InfoMatPop_SetState(void *, const char *, int);

extern int InfoMatPop_GetIndex(int);
extern int InfoMatPop_GetFlagTables(int, int *, int *);

InfoMatPop *InfoMatPop_Ctor(InfoMatPop *menu, int kind, int selection, int arg)
{
    Task_Ctor(menu, 0);
    menu->vtable = (void *)InfoMatPop_vtable;
    Layout_Init(&menu->layout);
    __vec_new(menu->icons, 4, sizeof(Surface), Surface_Ctor);
    void *sequence = ((char *)&menu->state);
    InfoMatPopState_Ctor(sequence);
    FileBuf_Ctor(((char *)&menu->text));

    menu->level = selection;
    menu->delay = 90;
    menu->iconCount = 0;
    menu->kind = arg;
    menu->f224 = kind;

    int flags[6] = {-1};
    int values[6] = {-1};
    if (InfoMatPop_GetFlagTables(InfoMatPop_GetIndex(kind), flags, values)) {
        int i;
        for (i = 0; i <= selection && i < 5; ++i) {
            if (flags[i] != -1)
                Flag_Set(flags[i], 1);
        }
    }

    Task_AddChild((int)g_RootTask, (int)menu);
    Task_SetPriority(menu, 7);
    InfoMatPop_SetState(sequence, InfoMatPop_UpdateOpen_method, 0);
    return menu;
}
}
