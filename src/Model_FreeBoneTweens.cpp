#include "game/model_data.h"
#include "game/model.h"
#include "game/model_parts.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"

void Model_FreeBoneTweens(Model *s)
{
    if (((ModelPartCmds *)s->parts)) {
        if (((ModelData *)s->data)) {
            for (int i = 0; i < ((ModelData *)s->data)->meshCount; i++) {
                if (((ModelPartCmds *)s->parts)[i].tweens) {
                    Mem_Free(((ModelPartCmds *)s->parts)[i].tweens);
                    ((ModelPartCmds *)s->parts)[i].tweens = 0;
                }
            }
        }
        s->flags &= ~0x200;
    }
}
