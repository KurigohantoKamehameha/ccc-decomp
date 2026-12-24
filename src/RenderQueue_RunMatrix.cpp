#include "game/psp_funcs.h"
#include "game/render_queue_funcs.h"

struct MtxCmd {
    int op;
    int pad[3];
    float m[16];
    int type;
    int pad2[3];
};

MtxCmd *RenderQueue_RunMatrix(MtxCmd *c)
{
    sceGuSetMatrix(c->type, c->m);
    return c + 1;
}
