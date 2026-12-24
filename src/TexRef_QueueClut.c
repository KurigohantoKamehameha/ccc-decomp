#include "game/tex_ref.h"

struct Img { unsigned short fmt; };
struct Clut { unsigned short id; char p[0xA]; int colors; };
struct T { char p[8]; struct Img *img; struct Clut *clut; };

extern int *g_RenderQueue;
int TexRef_GetClutBlocks(struct TexRef *);
void TexRef_QueueClut(struct TexRef *o){ if (o->flags & 4) { unsigned short f = ((struct T *)o->texture)->img->fmt; if (f == 4 || f == 5 || f == 6 || f == 7) { unsigned short id = ((struct T *)o->texture)->clut->id; int *c = (int *)*g_RenderQueue; int k, v; c[0] = 0xD; c[1] = id; c[2] = 0; c[3] = 0xFF; c[4] = 0; *g_RenderQueue += 0x14; *(int *)*g_RenderQueue = 0; k = TexRef_GetClutBlocks(o); c = (int *)*g_RenderQueue; v = ((struct T *)o->texture)->clut->colors; c[0] = 0xC; c[1] = k; c[2] = v; *g_RenderQueue += 0xC; *(int *)*g_RenderQueue = 0; } } }
