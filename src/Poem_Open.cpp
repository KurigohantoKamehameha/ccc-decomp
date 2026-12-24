#include "game/poem_task.h"

struct P2 {
    int a, b;
};
extern "C" struct PoemTask *g_Poem;
extern "C" struct P2 g_PoemPos;
extern "C" void *Mem_New(unsigned);
extern "C" void PoemTask_Ctor(struct PoemTask *);

extern "C" bool Poem_Open(void)
{
    if (!g_Poem) {
        g_PoemPos.a = 0;
        g_PoemPos.b = 0;
        struct PoemTask *r = 0;
        struct PoemTask *p = (struct PoemTask *)Mem_New(0xE0);
        if (p) {
            PoemTask_Ctor(p);
            r = p;
        }
        g_Poem = r;
    }
    return g_Poem != 0;
}
