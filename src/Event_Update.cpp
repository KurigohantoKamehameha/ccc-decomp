#include "game/save.h"
#include "game/script.h"
#include "game/event.h"
#include "game/render_task_funcs.h"
#include "game/field_funcs.h"
#include "game/script_funcs.h"
#include "game/field_effect_funcs.h"

extern "C" {
int Event_IsPakReady(Event *);
void Event_LoadFiles(void *);
void Event_StartMotions(Event *);
void Event_PrepareScript(Event *);
void EventRes_ReleaseActors(void *);
void Event_RestoreActors(Event *);
void Event_Close(void);

void Event_Update(Event *s)
{
    switch (s->state) {
    case 0:
        break;
    case 1:
        s->state = 2;
        break;
    case 2:
        if (Event_IsPakReady(s)) {
            Event_LoadFiles(s->res);
            Event_StartMotions(s);
            s->state = 4;
        }
        break;
    case 3:
        Event_PrepareScript(s);
        s->state = 4;
        break;
    case 4: {
        Script *t;
        if (g_GameState.pauseMode)
            break;
        if (Field_HasFlag(0x80))
            break;
        if (g_GameState.flags & 0x20000000)
            break;
        s->script.pc = Script_RunAt(&s->script, s->script.pc);
        t = (Script *)Field_GetScript();
        if (t) {
            int i;
            for (i = 0; i < t->subCount; i++) {
                if (s->skip && (i == 12 || i == 20))
                    continue;
                Script_UpdateSub(t, i);
            }
            RenderTask_UpdateAll((MobLayout *)t);
        }
        if (!s->script.pc)
            s->state = 6;
        break;
    }
    case 5:
        break;
    case 6:
        EventRes_ReleaseActors(s->res);
        FieldEffect_DeleteEventEffects();
        Event_RestoreActors(s);
        Event_Close();
        break;
    }
}
}
