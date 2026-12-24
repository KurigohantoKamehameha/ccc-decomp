#include "game/emitter.h"
struct EmitterEntry;

extern "C" {
Emitter *Elem_NewOrFail(void);
int Emitter_Setup(Emitter *, int, int, short, unsigned char, int);
void EmitterPool_FreeEmitter(Emitter *);

int EmitterPool_New(int a, EmitterEntry *emitterEntry, short c, unsigned char d, int e)
{
    Emitter *o = Elem_NewOrFail();
    if (o) {
        if (Emitter_Setup(o, a, (int)emitterEntry, c, d, e))
            return o->id;
        EmitterPool_FreeEmitter(o);
    }
    return -1;
}
}
