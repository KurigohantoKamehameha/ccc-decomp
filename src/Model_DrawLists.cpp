#include "game/model.h"
#include "game/model_data.h"
#include "game/model_parts.h"
#include "game/model_clip_funcs.h"
#include "game/model_funcs.h"
#include "game/psp_funcs.h"

extern "C" {
void Model_DrawLists(Model *o)
{
    int i;
    if (o->flags & 0x8000) {
        if (ModelClip_Draw(o))
            return;
    }
    if (!(o->flags & 0x100))
        Model_UpdateDrawLists(o);
    sceGuCallMode(0);
    if (!(o->flags & 0x18)) {
        for (i = 0; i < ((ModelData *)o->data)->meshCount; i++) {
            sceGuCallList(((ModelPartCmds *)o->parts)[i].commands);
        }
    } else {
        sceGuSetMatrix(2, o->matrix.m);
        sceGuCallList(o->partBuffer);
    }
}
}
