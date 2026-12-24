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
    int pad218;
    unsigned char active;
} Menu;

extern const char SgDir_vtable[1], SgDir_LoadAssets_method[1];
extern void *g_TaskList;
extern void Surface_Ctor(Icon *);
extern void __vec_new(Icon *, int, unsigned int, void (*)(Icon *));
extern void SgDirState_Ctor(void *);
extern void FileBuf_Ctor(void *);
extern void Task_SetPriority(void *, int);
extern void SgDir_SetState(void *, const char *, int);

Menu *SgDir_Ctor(Menu *menu, int selection)
{
    List_Init(menu, 0);
    menu->type = SgDir_vtable;
    Layout_Init(&menu->layout);
    __vec_new(menu->icons, 4, sizeof(Icon), Surface_Ctor);
    void *sequence = menu->sequence;
    SgDirState_Ctor(sequence);
    FileBuf_Ctor(menu->buffer);

    menu->selection = selection;
    menu->active = 0;
    if (menu->selection < 0) {
        menu->selection = 0;
    } else if (menu->selection >= 3) {
        menu->selection = 2;
    }

    List_PushBack(g_TaskList, menu);
    Task_SetPriority(menu, 7);
    SgDir_SetState(sequence, SgDir_LoadAssets_method, 0);
    return menu;
}
