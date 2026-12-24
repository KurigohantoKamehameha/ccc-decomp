#include "game/actor_funcs.h"
#include "game/model_funcs.h"
#include "game/palette_anim_funcs.h"

extern "C" {
static inline void ApplyPaletteAnims(Actor *actor)
{
    int i;
    for (i = 0; i < 4; i++)
        PaletteAnim_Apply(&actor->paletteAnims[i]);
}

static inline void RestorePaletteAnims(Actor *actor)
{
    int i;
    for (i = 0; i < 4; i++)
        PaletteAnim_Restore(&actor->paletteAnims[i]);
}

void Actor_Draw(Actor *actor)
{
    ApplyPaletteAnims(actor);
    Model_DrawSorted(&actor->model);
    RestorePaletteAnims(actor);
}
}
