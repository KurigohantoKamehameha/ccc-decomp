#include "game/panel_surface.h"

struct Base {
    char p[0x44];
    virtual ~Base();
    virtual void Update();
};

struct It : Base {
    int a, b;
};

struct O {
    It items[10];
    Surface a, b, c;
};

extern "C" void Surface_Draw(Surface *);

extern "C" void StatusMenu_DrawExtraPanel(void *oArg)
{
    O *o = (O *)oArg;
    Surface_Draw(&o->a);
    Surface_Draw(&o->b);
    Surface_Draw(&o->c);
    for (int i = 0; i < 10; i++)
        o->items[i].Update();
}
