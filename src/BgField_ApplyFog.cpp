#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/render_queue_funcs.h"
#include "game/render_queue_globals.h"

extern "C" {
typedef struct Cmd {
    int op;
    int a;
    float x;
    float y;
} Cmd;

inline void Put(BgField *o)
{
    float x = o->fogNear;
    float y = o->fogFar;
    int a = o->fogColor;
    Cmd *c = (Cmd *)*g_RenderQueue;
    c->op = 4;
    c->a = a;
    c->x = x;
    c->y = y;
    *g_RenderQueue += 0x10;
    *(int *)*g_RenderQueue = 0;
}

void BgField_ApplyFog(BgField *bgField)
{
    RenderQueue_Select(1);
    Put(bgField);
    RenderQueue_Select(0);
    Put(bgField);
    RenderQueue_Flush();
}
}
