#include "game/layout.h"
#include "game/file_buf_funcs.h"
#include "game/gauge_funcs.h"
#include "game/layout_funcs.h"
#include "game/status_menu_funcs.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"

extern "C" {
struct List;
extern char StatusMenu_vtable[1], StatusMenu_LoadPack_method[1];
extern void *g_RootTask;
void *Task_Ctor(void *, int);
void *Layout_Ctor(void *);
void *__vec_new(void *, int, int, void *(*)(void *));
void *StatusMenuState_Ctor(void *);
void Task_AddChild(void *, void *);
void StatusMenu_SetState(void *, const void *, int);

struct T {
    char l[0x44];
    void *v44;
    char p48[8];
    char m[0xF54];
    int page, shownPage, skillsOpen, column, row;
    unsigned char finished;
};

char *StatusMenu_Ctor(char *s)
{
    Task_Ctor(s, 0);
    ((T *)s)->v44 = StatusMenu_vtable;
    Layout_Init((Layout *)(0x50 + s));
    __vec_new(s + 0xB0, 2, 0x50, (void *(*)(void *))Surface_Ctor);
    Surface_Ctor((Surface *)(0x150 + s));
    __vec_new(s + 0x1A0, 2, 0x50, (void *(*)(void *))Surface_Ctor);
    __vec_new(s + 0x240, 2, 0x50, (void *(*)(void *))Surface_Ctor);
    Gauge_Ctor((Gauge *)(0x2E0 + s));
    Gauge_Ctor((Gauge *)(0x320 + s));
    __vec_new(0x360 + s, 5, 0x50, (void *(*)(void *))Surface_Ctor);
    __vec_new(0x4F0 + s, 5, 0x50, (void *(*)(void *))Surface_Ctor);
    __vec_new(s + 0x680, 5, 0x50, (void *(*)(void *))Surface_Ctor);
    __vec_new(0x810 + s, 5, 0x50, (void *(*)(void *))Surface_Ctor);
    __vec_new(s + 0x9A0, 2, 0x50, (void *(*)(void *))Surface_Ctor);
    Surface_Ctor((Surface *)(0xA40 + s));
    Gauge_Ctor((Gauge *)(0xA90 + s));
    Gauge_Ctor((Gauge *)(s + 0xAD0));
    __vec_new(s + 0xB10, 10, 0x50, (void *(*)(void *))Surface_Ctor);
    Surface_Ctor((Surface *)(s + 0xE30));
    Surface_Ctor((Surface *)(0xE80 + s));
    Surface_Ctor((Surface *)(0xED0 + s));
    Layout_Ctor((Layout *)(s + 0xF20));
    FileBuf_Ctor((FileRef *)(0xF80 + s));
    StatusMenuState_Ctor(s + 0xF8C);
    T *t = (T *)s;
    t->finished = 0;
    t->page = -1;
    t->shownPage = -1;
    t->skillsOpen = -1;
    int x = 0;
    t->column = x;
    int y = 0;
    t->row = y;
    Task_AddChild(g_RootTask, s);
    Task_SetPriority((Backlog *)s, 7);
    StatusMenu_SetState(0xF8C + s, StatusMenu_LoadPack_method, 0);
    return s;
}
}
