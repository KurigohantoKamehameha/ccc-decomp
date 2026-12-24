#include "game/funcs.h"
#include "game/script.h"
#include "game/script_task.h"

extern "C" {
typedef struct Scr {
    char pad[0x44];
    int owner;
    char pad2[0xD4 - 0x48];
    void *parent;
    char pad3[0xE0 - 0xD8];
} Scr;

typedef struct Task {
    char d[0x1E0];
} Task;

extern char ScriptTask_vtable[];
extern void ListLink_Init(void *);
extern void *__vec_new(void *, int, int, void *);
extern void *memset(void *, int, unsigned int);

ScriptTask *ScriptTask_Ctor(ScriptTask *m, int count, int nscr, int ntask)
{
    int i;
    int j;
    Task_Ctor(m, 0);
    m->vtable = ScriptTask_vtable;
    Script_Init((Script *)m->script);
    ListLink_Init(m->link);
    m->id = 0x100;
    m->scriptCount = nscr;
    m->scripts = __vec_new(0, nscr, sizeof(Scr), Script_Init);
    for (i = 0; i < m->scriptCount; i++) {
        ((Scr *)m->scripts)[i].parent = m->script;
        ((Scr *)m->scripts)[i].owner = m->owner;
    }
    m->varCount = count;
    m->vars = Mem_NewArray(m->varCount * 4);
    memset(m->vars, 0, m->varCount * 4);
    m->taskCount = ntask;
    m->tasks = __vec_new(0, ntask, sizeof(Task), 0);
    for (j = 0; j < m->taskCount; j++)
        RenderTask_Clear(&((Task *)m->tasks)[j]);
    return m;
}
}
