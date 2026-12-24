#include "game/model.h"
#include "game/model_data.h"
#include "game/model_parts.h"

extern "C" {
int ModelClip_Draw(Model *);
void Model_UpdateDrawLists(Model *);
void sceGuCallMode(int);
void sceGuSetMatrix(int, const float *);
void sceGuCallList(const void *);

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
