#include "game/bg_field.h"

typedef struct E { int flags; char pad[0xC]; char m[0x270]; char f280[0x6C0 - 0x280]; } E;

int Model_FindTexture(void *, int);
void PaletteAnim_SetParams(void *, float, unsigned char, unsigned char, unsigned char, unsigned char);
void PaletteAnim_SetTexture(void *, int);
void Model_SetFlags(void *, int);
void BgField_StartPaletteAnim(BgField *m, int i, int id, int r, int g, int b, int a, float t)
{
    int k = Model_FindTexture(((E *)m->models)[i].m, id);
    if (k == 0) return;
    PaletteAnim_SetParams(((E *)m->models)[i].f280, t, r, g, b, a);
    PaletteAnim_SetTexture(((E *)m->models)[i].f280, k);
    Model_SetFlags(((E *)m->models)[i].m, 0x1000);
}
