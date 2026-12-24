#include "game/script.h"

extern "C" void *Mem_New(int);

inline void *operator new(unsigned n)
{
    return Mem_New(n);
}

struct H {
    int v;

    H(int x) : v(x) {}
};

struct X {
    char d[0x2D00];
    X();
};

struct O {
    int state;
    int scriptOffset;
    char a8[0x78];
    int restoreCount;
    unsigned char keepActorsVisible;
    char p85[3];
    H hiddenActors[20];
    int hiddenActorCount;
    unsigned char replaceNextPak;
    char pDD[3];
    char script[0xE0];
    X *res;
    unsigned char skip;
};

extern "C" char EventActorRestore_Ctor[], EventHiddenActor_Ctor[];
extern "C" void __vec_new(void *, int, int, void *);
extern "C" void Event_PrepareScript(O *);

extern "C" O *Event_Ctor(O *o, int a)
{
    int i;
    o->state = 4;
    o->scriptOffset = 0;
    __vec_new(o->a8, 10, 0xC, EventActorRestore_Ctor);
    o->restoreCount = 0;
    o->keepActorsVisible = 0;
    __vec_new(o->hiddenActors, 20, 4, EventHiddenActor_Ctor);
    o->hiddenActorCount = 0;
    o->replaceNextPak = 0;
    Script_Init((Script *)o->script);
    o->res = 0;
    o->skip = 0;
    o->scriptOffset = a;
    o->res = new X;
    for (i = 0; i < 20; i++)
        o->hiddenActors[i] = H(-1);
    Event_PrepareScript(o);
    return o;
}
