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

struct T;

bool AreaTitle_Open(int a)
{
    if (!g_AreaTitle && a >= 0 && a < 0x19) {
        T *r = 0;
        T *p = (T *)Mem_New(0x100);
        if (p) {
            AreaTitle_Ctor((AreaTitle *)p, a);
            r = p;
        }
        g_AreaTitle = (AreaTitle *)r;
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

int AreaTitle_Get(void)
{
    return (int)g_AreaTitle;
}

void AreaTitle_Update(AreaTitle *areaTitle)
{
    switch (areaTitle->state) {
    case 0:
        sprintf(areaTitle->name, "%sloca_%02d.txb", "interface/dungeon/", areaTitle->index + 1);
        if (!LayoutRes_Load("interface/dungeon/are_title.dat", 0x3C, (void *)1) ||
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
    Task_AddChild((Task *)g_RootTask, (Task *)title);
    Task_SetPriority((Task *)title, 7);
    return title;
}

void AreaTitle_Dtor(AreaTitle *areaTitle, int f)
{
    if (areaTitle) {
        areaTitle->vtable = (void *)AreaTitle_vtable;
        Layout_Release((Layout *)((char *)areaTitle + 0x50));
        TexBank_Free(0x115);
        ResTable_Remove(0x15);
        LayoutRes_Unload(0x3C);
        Layout_Delete((Layout *)((char *)areaTitle + 0x50), 2);
        Task_Dtor((Task *)areaTitle, 0);
        if (f & 1)
            Mem_Free(areaTitle);
    }
}
