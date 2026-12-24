#include "game/emitter.h"

extern "C" {
Emitter *Elem_NewOrFail(void);
int Emitter_Setup(Emitter *, int, int, short, unsigned char, int);
void EmitterPool_FreeEmitter(Emitter *);

int EmitterPool_New(int a, int b, short c, unsigned char d, int e)
{
    Emitter *o = Elem_NewOrFail();
    if (o) {
        if (Emitter_Setup(o, a, b, c, d, e))
            return o->id;
        EmitterPool_FreeEmitter(o);
    }
    return -1;
}
}
