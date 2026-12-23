#include "game/funcs.h"
typedef struct Sound { void *buf; char pad[0x19C80 - 4]; void *vt; } Sound;
extern void *D_08A2D098[];
extern Sound *g_Sound;
void func_08912F38(Sound *);
void func_08912FB4(Sound *);
void func_08913248(Sound *);
void List_ClearNoFail_089A51C0(Sound *);
void func_08911C9C(Sound *s, int flag)
{
    if (s) {
        s->vt = D_08A2D098;
        func_08912F38(s);
        func_08912FB4(s);
        g_Sound = 0;
        func_08913248(s);
        List_ClearNoFail_089A51C0(s);
        if (s->buf) Mem_Free(s->buf);
        if (flag & 1) Mem_Free(s);
    }
}
