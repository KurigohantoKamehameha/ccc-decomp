#include "game/ref.h"
#include "game/poem_task.h"
#include "game/mem_funcs.h"
#include "game/poem_funcs.h"
#include "game/poem_task_funcs.h"

struct P2 {
    int a, b;
};

extern "C" REF(struct PoemTask) g_Poem;
extern "C" struct P2 g_PoemPos;

bool Poem_Open(void)
{
    if (!g_Poem) {
        g_PoemPos.a = 0;
        g_PoemPos.b = 0;
        struct PoemTask *poemTask = 0;
        struct PoemTask *created = (struct PoemTask *)Mem_New(0xE0);
        if (created) {
            PoemTask_Ctor(created);
            poemTask = created;
        }
        g_Poem = poemTask;
    }
    return g_Poem != 0;
}
