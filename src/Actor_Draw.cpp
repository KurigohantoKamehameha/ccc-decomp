#include "game/actor_funcs.h"

extern "C" {
void PaletteAnim_Apply(PaletteAnim *);
void PaletteAnim_Restore(PaletteAnim *);
void Model_DrawSorted(Model *);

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
