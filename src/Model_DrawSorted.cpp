#include "game/model.h"
#include "game/model_clip_funcs.h"
#include "game/model_funcs.h"
#include "game/psp_funcs.h"
#include "game/render_queue_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/render_queue_globals.h"

extern "C" {
typedef struct StateCmd {
    int op;
    int state;
    unsigned char on;
} StateCmd;

typedef struct FogCmd {
    int op;
    int color;
    float fogNear;
    float fogFar;
} FogCmd;

typedef struct CallCmd {
    int op;
    int list;
} CallCmd;

static inline void PutFog(float n, float f, int color)
{
    FogCmd *k = (FogCmd *)*g_RenderQueue;
    k->op = 4;
    k->color = color;
    k->fogNear = n;
    k->fogFar = f;
    *g_RenderQueue += 0x10;
    *(int *)*g_RenderQueue = 0;
}

static inline void PutState(int state, unsigned char on)
{
    StateCmd *k = (StateCmd *)*g_RenderQueue;
    k->op = 0xA;
    k->state = state;
    k->on = on;
    *g_RenderQueue += 0xC;
    *(int *)*g_RenderQueue = 0;
}

static inline void PutCall(int list)
{
    CallCmd *k = (CallCmd *)*g_RenderQueue;
    k->op = 0x1E;
    k->list = list;
    *g_RenderQueue += 8;
    *(int *)*g_RenderQueue = 0;
}

void Model_DrawSorted(Model *o)
{
    int *c;
    if (!(o->flags & 0x8000) || !ModelClip_Draw(o)) {
        if (!(o->flags & 0x100))
            Model_UpdateDrawLists(o);
        if (!(o->flags & 0x18)) {
            Model_QueueDraw(o);
        } else if (o->alpha != 0xFF) {
            RenderQueue_Select(1);
            if (o->flags & 0x10000) {
                PutState(7, 1);
                PutFog(o->fogNear, o->fogFar, o->fogColor);
            }
            c = (int *)*g_RenderQueue;
            c[0] = 0x12;
            sceVfpuMemcpy((unsigned int *)(c + 4), (const unsigned int *)o->matrix.m, 0x40);
            *g_RenderQueue += 0x50;
            *(int *)*g_RenderQueue = 0;
            PutCall(((int)o->partBuffer));
            c = (int *)*g_RenderQueue;
            c[0] = 0x13;
            *g_RenderQueue += 4;
            *(int *)*g_RenderQueue = 0;
        } else {
            sceGuSetMatrix(2, o->matrix.m);
            sceGuCallMode(0);
            sceGuCallList(o->partBuffer);
        }
    }
}
}
