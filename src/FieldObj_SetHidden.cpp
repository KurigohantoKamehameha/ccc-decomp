#include "game/field_obj.h"

struct Flags {
    char a, b, c, d;

    void set(char a_, char b_, char c_, char d_)
    {
        a = a_;
        b = b_;
        c = c_;
        d = d_;
    }
};

struct Obj {
    char pad[0x1C0];
    Flags flags;
};

extern "C" FieldObj *FieldObj_FindByName(int, int);

extern "C" void FieldObj_SetHidden(int a, int b, int hide)
{
    FieldObj *s = FieldObj_FindByName(a, b);
    if (!s)
        return;
    Obj *o = ((Obj *)s->model);
    if (!o)
        return;
    if (hide)
        o->flags.set(0, 0, 0, 0);
    else
        o->flags.set(1, 1, 1, 1);
}
