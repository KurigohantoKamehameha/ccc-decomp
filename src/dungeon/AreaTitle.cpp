#include "game/addr.h"
#include "game/area_title.h"
#include "game/area_title_funcs.h"
#include "game/area_title_globals.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/res_table_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#ifdef CCC_PORT
#include "wide.h"
#endif

struct T;

bool AreaTitle_Open(int area)
{
    if (!g_AreaTitle && area >= 0 && area < 0x19) {
        T *title = 0;
        T *memory = (T *)Mem_New(0x100);
        if (memory) {
            AreaTitle_Ctor((AreaTitle *)memory, area);
            title = memory;
        }
        g_AreaTitle = (AreaTitle *)title;
    }
    return g_AreaTitle != 0;
}

void AreaTitle_Close(void)
{
    if (!(g_AreaTitle == 0)) {
        g_AreaTitle->done = 0x1;
    }
    g_AreaTitle = 0;
}

Addr AreaTitle_Get(void)
{
    return (Addr)g_AreaTitle;
}

void AreaTitle_Update(AreaTitle *areaTitle)
{
    switch (areaTitle->state) {
    case 0:
        sprintf(areaTitle->name, "%sloca_%02d.txb", "interface/dungeon/", areaTitle->index + 1);
        if (!LayoutRes_Load("interface/dungeon/are_title.dat", 0x3C, (int)1) ||
            !ResTable_Add("interface/dungeon/location.mob", 0x15) || !TexBank_Load(areaTitle->name, 0x115, 0)) {
            areaTitle->state = 2;
            break;
        }
        Layout_Setup(&areaTitle->layout, 0x3C, 0x15, 0x115, 1, 1);
        Layout_PlayMotion(&areaTitle->layout, 0, 1, 0);
        areaTitle->state++;
        break;
    case 1:
        if (Layout_IsMotionStop(&areaTitle->layout))
            areaTitle->state++;
        break;
    case 2:
        AreaTitle_Close();
        return;
    }
    Layout_Update(&areaTitle->layout);
}

void AreaTitle_Draw(AreaTitle *areaTitle)
{
#ifdef CCC_PORT
    WidePlace edges(LABEL_EDGE);
#endif
    Layout_Draw(&areaTitle->layout);
}

AreaTitle *AreaTitle_Ctor(AreaTitle *title, int index)
{
    Task_Ctor((Task *)title, 0);
    title->vtable = AreaTitle_vtable;
    Layout_Init(&title->layout);
    title->state = 0;
    title->index = index;
    memset(title->name, 0, sizeof(title->name));
    Task_AddChild(g_RootTask, (Task *)title);
    Task_SetPriority((Task *)title, 7);
    return title;
}

void AreaTitle_Dtor(AreaTitle *areaTitle, int flags)
{
    if (areaTitle) {
        areaTitle->vtable = AreaTitle_vtable;
        Layout_Release(&areaTitle->layout);
        TexBank_Free(0x115);
        ResTable_Remove(0x15);
        LayoutRes_Unload(0x3C);
        Layout_Delete(&areaTitle->layout, 2);
        Task_Dtor((Task *)areaTitle, 0);
        if (flags & 1)
            Mem_Free(areaTitle);
    }
}
