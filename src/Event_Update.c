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
void Event_StartMotions(S *);
void Event_PrepareScript(S *);
Script *Field_GetScript(void);
void RenderTask_UpdateAll(Script *);
void EventRes_ReleaseActors(void *);
void FieldEffect_DeleteEventEffects(void);
void Event_RestoreActors(S *);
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
            Event_StartMotions(s);
            s->st = 4;
        }
        break;
    case 3:
        Event_PrepareScript(s);
        s->st = 4;
        break;
    case 4: {
        Script *t;
        if (g_GameState.f0) break;
        if (Field_HasFlag(0x80)) break;
        if (g_GameState.flags & 0x20000000) break;
        s->pc = Script_RunAt(s->script, s->pc);
        t = Field_GetScript();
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
        EventRes_ReleaseActors(s->obj);
        FieldEffect_DeleteEventEffects();
        Event_RestoreActors(s);
        Event_Close();
        break;
    }
}
