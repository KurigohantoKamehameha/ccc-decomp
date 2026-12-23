#include "game/palette_anim.h"

struct Node { char pad[0xC]; Node* fC; };

extern "C" void Palette_Rotate(Node*, int, int, int, int);
extern "C" void PaletteAnim_Update(PaletteAnim* o){ Node* p = ((Node *)o->texture); if (!p) return; if (o->time >= 1.0f) o->time -= 1.0f; o->time += o->speed; if (o->time < 1.0f) return; if (!p->fC) return; o->savedClut = p->fC->fC; p->fC->fC = (Node*)o; Palette_Rotate(((Node *)o->texture)->fC, o->row, o->start, o->count, o->backwards); ((Node *)o->texture)->fC->fC = ((Node *)o->savedClut); }
