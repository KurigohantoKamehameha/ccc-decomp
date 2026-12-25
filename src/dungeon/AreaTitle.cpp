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

extern "C" {
extern const char D_089BBF88[1];
extern const char D_089BBF98[1];
extern const char D_089BBFAC[1];
extern const char D_089BBFCC[1];
}

struct T;

bool AreaTitle_Open(int a)
{
    if (!g_AreaTitle && a >= 0 && a < 0x19) {
        T *r = 0;
        T *p = (T *)Mem_New(0x100);
        if (p) {
            AreaTitle_Ctor(p, a);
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
    return;
}

int AreaTitle_Get(void)
{
    return (int)g_AreaTitle;
}

void AreaTitle_Update(AreaTitle *areaTitle)
{
    switch (areaTitle->state) {
    case 0:
        sprintf(areaTitle->name, D_089BBF88, D_089BBF98, areaTitle->index + 1);
        if (!LayoutRes_Load(D_089BBFAC, 0x3C, (void *)1) || !ResTable_Add(D_089BBFCC, 0x15) ||
            !TexBank_Load(areaTitle->name, 0x115, 0)) {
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

void *AreaTitle_Ctor(void *arg0, int arg1)
{
    Task_Ctor((Task *)arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = (int *)&AreaTitle_vtable;
    Layout_Init((Layout *)(void *)((signed char *)arg0 + 0x50));
    (*(int *)((char *)arg0 + 0xB0)) = 0;
    (*(int *)((char *)arg0 + 0xB4)) = arg1;
    memset(((void *)((signed char *)arg0 + 0xB8)), 0, 0x40);
    Task_AddChild((Task *)g_RootTask, (Task *)arg0);
    Task_SetPriority((Task *)arg0, 7);
    return arg0;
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
