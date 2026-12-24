#include "game/funcs.h"
#include "game/layout.h"
Layout *Layout_Init(Layout *);

typedef struct Icon {
    char fields[0x50];
} Icon;

typedef struct {
    char pad[0x44];
    const void *type;
    char pad48[8];
    Layout layout;
    Icon icons[4];
    char sequence[0x18];
    char buffer[0xC];
    int selection;
    int duration, frame, arg, kind;
} Menu;

extern const char InfoMatPop_vtable[1], InfoMatPop_UpdateOpen_method[1];
extern void *g_TaskList;
extern void Surface_Ctor(Icon *);
extern void __vec_new(Icon *, int, unsigned int, void (*)(Icon *));
extern void InfoMatPopState_Ctor(void *);
extern void FileBuf_Ctor(void *);
extern void Task_SetPriority(void *, int);
extern void InfoMatPop_SetState(void *, const char *, int);

extern int InfoMatPop_GetIndex(int);
extern int InfoMatPop_GetFlagTables(int, int *, int *);

Menu *InfoMatPop_Ctor(Menu *menu, int kind, int selection, int arg)
{
    List_Init(menu, 0);
    menu->type = InfoMatPop_vtable;
    Layout_Init(&menu->layout);
    __vec_new(menu->icons, 4, sizeof(Icon), Surface_Ctor);
    void *sequence = menu->sequence;
    InfoMatPopState_Ctor(sequence);
    FileBuf_Ctor(menu->buffer);

    menu->selection = selection;
    menu->duration = 90;
    menu->frame = 0;
    menu->arg = arg;
    menu->kind = kind;

    int flags[6] = {-1};
    int values[6] = {-1};
    if (InfoMatPop_GetFlagTables(InfoMatPop_GetIndex(kind), flags, values)) {
        int i;
        for (i = 0; i <= selection && i < 5; ++i) {
            if (flags[i] != -1)
                Flag_Set(flags[i], 1);
        }
    }

    List_PushBack(g_TaskList, menu);
    Task_SetPriority(menu, 7);
    InfoMatPop_SetState(sequence, InfoMatPop_UpdateOpen_method, 0);
    return menu;
}
