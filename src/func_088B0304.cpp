#include "game/layout.h"

extern "C" {
struct List;
extern char D_08A2CB48[1], D_089BACE0[1];
extern void *g_TaskList;
void *List_Init(void *, int);
void *Layout_Init(void *);
void *Layout_Ctor(void *);
void *Surface_Ctor(void *);
void *__vec_new(void *, int, int, void *(*)(void *));
void *func_08878CFC(void *);
void *FileBuf_Ctor(void *);
void *StatusMenuState_Ctor(void *);
void List_PushBack(void *, void *);
void Task_SetPriority(void *, int);
void StatusMenu_SetState(void *, const void *, int);
struct T { char l[0x44]; void *v44; char p48[8]; char m[0xF54]; int fA4, fA8, fAC, fB0, fB4; unsigned char fB8; };
char *func_088B0304(char *s)
{
    List_Init(s, 0);
    ((T *)s)->v44 = D_08A2CB48;
    Layout_Init(0x50 + s);
    __vec_new(s + 0xB0, 2, 0x50, Surface_Ctor);
    Surface_Ctor(0x150 + s);
    __vec_new(s + 0x1A0, 2, 0x50, Surface_Ctor);
    __vec_new(s + 0x240, 2, 0x50, Surface_Ctor);
    func_08878CFC(0x2E0 + s);
    func_08878CFC(0x320 + s);
    __vec_new(0x360 + s, 5, 0x50, Surface_Ctor);
    __vec_new(0x4F0 + s, 5, 0x50, Surface_Ctor);
    __vec_new(s + 0x680, 5, 0x50, Surface_Ctor);
    __vec_new(0x810 + s, 5, 0x50, Surface_Ctor);
    __vec_new(s + 0x9A0, 2, 0x50, Surface_Ctor);
    Surface_Ctor(0xA40 + s);
    func_08878CFC(0xA90 + s);
    func_08878CFC(s + 0xAD0);
    __vec_new(s + 0xB10, 10, 0x50, Surface_Ctor);
    Surface_Ctor(s + 0xE30);
    Surface_Ctor(0xE80 + s);
    Surface_Ctor(0xED0 + s);
    Layout_Ctor((Layout *)(s + 0xF20));
    FileBuf_Ctor(0xF80 + s);
    StatusMenuState_Ctor(s + 0xF8C);
    T *t = (T *)s; t->fB8 = 0; t->fA4 = -1; t->fA8 = -1; t->fAC = -1; int x = 0; t->fB0 = x; int y = 0; t->fB4 = y; List_PushBack(g_TaskList, s); Task_SetPriority(s, 7);
    StatusMenu_SetState(0xF8C + s, D_089BACE0, 0);
    return s;
}
}
