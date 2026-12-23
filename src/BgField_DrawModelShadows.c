#include "game/bg_field.h"

typedef struct Actor { int flags; char pad0[0xC]; char body[0x270]; char sound[4]; } Actor;

void PaletteAnim_Apply(void *);
void Model_DrawLists(void *);
void PaletteAnim_Restore(void *);

void BgField_DrawModelShadows(BgField *s)
{
    Actor **it = s->animPartsBegin;
    Actor **end = s->animPartsEnd;
    while (it != end) {
        Actor **next = it + 1;
        if (!((*it)->flags & 1) || (*it)->flags & 0x20) {
            it = next;
            continue;
        }
        PaletteAnim_Apply((*it)->sound);
        Model_DrawLists((*it)->body);
        PaletteAnim_Restore((*it)->sound);
        it = next;
    }
}
