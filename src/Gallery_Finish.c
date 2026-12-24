#include "game/gallery_screen.h"

struct P { int a[7]; unsigned char c; unsigned char on; };

void Gallery_SetParam(void *, struct P *);
void Gallery_Finish(struct GalleryScreen *o){ struct P p; p.a[0] = o->params.f0; p.a[1] = o->params.f4; p.a[2] = o->params.image; p.a[3] = o->params.motion; p.a[4] = o->params.option; p.a[5] = o->params.index; p.a[6] = o->params.voice; p.c = o->params.active; p.on = 1; Gallery_SetParam(((char *)&o->state), &p); }
