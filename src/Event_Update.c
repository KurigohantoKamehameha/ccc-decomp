#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/script.h"
typedef struct S {
    int st;
    char p4[0xE0 - 4];
    char script[8];
    unsigned int *pc;
    char pEC[0x1C0 - 0xEC];
    void *obj;
    unsigned char skip;
} S;

int Event_IsPakReady(S *);
void Event_LoadFiles(void *);
void func_088D9800(S *);
void func_088D9388(S *);
Script *func_0896852C(void);
void RenderTask_UpdateAll(Script *);
void func_088D68B0(void *);
void func_0895B23C(void);
void func_088D93D0(S *);
void Event_Close(void);
void Event_Update(S *s)
{
    switch (s->st) {
    case 0:
        break;
    case 1:
        s->st = 2;
        break;
    case 2:
        if (Event_IsPakReady(s)) {
            Event_LoadFiles(s->obj);
            func_088D9800(s);
            s->st = 4;
        }
        break;
    case 3:
        func_088D9388(s);
        s->st = 4;
        break;
    case 4: {
        Script *t;
        if (g_GameState.f0) break;
        if (Field_HasFlag(0x80)) break;
        if (g_GameState.flags & 0x20000000) break;
        s->pc = Script_RunAt(s->script, s->pc);
        t = func_0896852C();
        if (t) {
            int i;
            for (i = 0; i < t->subCount; i++) {
                if (s->skip && (i == 12 || i == 20)) continue;
                Script_UpdateSub(t, i);
            }
            RenderTask_UpdateAll(t);
        }
        if (!s->pc) s->st = 6;
        break;
    }
    case 5:
        break;
    case 6:
        func_088D68B0(s->obj);
        func_0895B23C();
        func_088D93D0(s);
        Event_Close();
        break;
    }
}
