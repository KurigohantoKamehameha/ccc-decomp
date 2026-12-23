typedef struct Obj { char p0[0xD8]; short id; } Obj;
Obj *Elem_NewOrFail(void);
int Emitter_Setup(Obj *, int, int, short, unsigned char, int);
void EmitterPool_FreeEmitter(Obj *);
int EmitterPool_New(int a, int b, short c, unsigned char d, int e)
{
    Obj *o = Elem_NewOrFail();
    if (o) {
        if (Emitter_Setup(o, a, b, c, d, e)) return o->id;
        EmitterPool_FreeEmitter(o);
    }
    return -1;
}
