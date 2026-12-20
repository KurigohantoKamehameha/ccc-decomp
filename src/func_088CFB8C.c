#include "game/save.h"
typedef struct Actor { char pad0[0x40]; unsigned int flags; } Actor;
typedef struct Panel { char pad0[0x1AC]; void *view; char pad1B0[0x5E7 - 0x1B0]; unsigned char on; } Panel;
void func_0893CBC4(int a);
Actor *Actor_FindById(int id);
void func_088DE7EC(int a);
void func_088DE84C(void);
void func_088CD410(void *view, unsigned char on);
void func_088CFB8C(Panel *p, unsigned char on)
{
    unsigned char prev = p->on;
    Actor *a;
    if (on == 1) {
        func_0893CBC4(0);
        a = Actor_FindById(g_Save.f8);
        if (a != 0)
            a->flags &= ~0x54000;
        a = Actor_FindById(g_Save.f24);
        if (a != 0)
            a->flags |= 0x54000;
        p->on = 1;
        if (prev != p->on)
            func_088DE7EC(1);
    } else {
        func_0893CBC4(1);
        a = Actor_FindById(g_Save.f8);
        if (a != 0)
            a->flags |= 0x54000;
        a = Actor_FindById(g_Save.f24);
        if (a != 0)
            a->flags &= ~0x54000;
        p->on = 0;
        if (prev != p->on)
            func_088DE84C();
    }
    if (p->view != 0)
        func_088CD410(p->view, p->on);
}
