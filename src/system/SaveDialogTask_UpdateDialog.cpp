#include "game/save_dialog_task_funcs.h"

extern "C" {
typedef struct M M;
typedef struct W W;

struct M {
    char q[8];
    unsigned char b0, b1;
    char p[2];
};

struct W {
    char pad[0x44];
    void *vt;
    M m48;
    char p2[0x690 - 0x54];
    unsigned char b314;
};

static inline unsigned char Ready(M *m)
{
    return m->b0 && m->b1;
}

extern void SaveDialog_Update(M *);

extern void SaveDialogTask_UpdateDialog(void *wArg)
{
    W *w = (W *)wArg;
    if (w->b314 && Ready(&w->m48))
        SaveDialog_Update(&w->m48);
}
}
