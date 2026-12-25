#include "game/script.h"
#include "game/script_funcs.h"
#include "game/mem_funcs.h"
#include "game/event_funcs.h"

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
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

void *Event_Ctor(void *o, int a)
{
    int i;
    ((O *)o)->state = 4;
    ((O *)o)->scriptOffset = 0;
    __vec_new(((O *)o)->a8, 10, 0xC, EventActorRestore_Ctor);
    ((O *)o)->restoreCount = 0;
    ((O *)o)->keepActorsVisible = 0;
    __vec_new(((O *)o)->hiddenActors, 20, 4, EventHiddenActor_Ctor);
    ((O *)o)->hiddenActorCount = 0;
    ((O *)o)->replaceNextPak = 0;
    Script_Init((Script *)((O *)o)->script);
    ((O *)o)->res = 0;
    ((O *)o)->skip = 0;
    ((O *)o)->scriptOffset = a;
    ((O *)o)->res = new X;
    for (i = 0; i < 20; i++)
        ((O *)o)->hiddenActors[i] = H(-1);
    Event_PrepareScript((Event *)((O *)o));
    return ((O *)o);
}
