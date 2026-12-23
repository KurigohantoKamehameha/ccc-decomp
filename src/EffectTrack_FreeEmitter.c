typedef struct E { char p[0xDA]; short grp; char q[0xEA - 0xDC]; unsigned short busy; } E;
typedef struct O { char p[8]; short h[32]; short pad48; unsigned char n; } O;
extern E *EmitterPool_Get(int);
extern void EmitterPool_Free(int);

void EffectTrack_FreeEmitter(O *o, int idx)
{
    int last = 1;
    int i;
    for (i = 0; i < 32; i++) {
        E *e = EmitterPool_Get(o->h[i]);
        if (e && e->grp == o->h[idx]) {
            if (!e->busy) {
                EmitterPool_Free(o->h[i]);
                o->h[i] = -1;
                o->n--;
            } else last = 0;
        }
    }
    if (last) {
        EmitterPool_Free(o->h[idx]);
        o->h[idx] = -1;
        if (o->n > 0) o->n--;
    }
}
