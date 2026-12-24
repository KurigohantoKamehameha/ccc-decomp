#include "game/game_camera_funcs.h"

struct B {
    char pad[0x44];
    virtual ~B();
    virtual void f1();
};

struct C : B {
    unsigned flags;
};

int GameCamera_UpdateIfDirty(void *c)
{
    if (((C *)c)->flags & 0x20) {
        ((C *)c)->f1();
        ((C *)c)->flags &= ~0x20;
        return 1;
    }
    return 0;
}
