#include "game/tex_ref.h"

struct TexHdr {
    unsigned short type;
    unsigned short x;
    unsigned short w;
    unsigned short h;
};

struct Tex {
    int a, b;
    TexHdr *hdr;
};

extern "C" void TexRef_SetTexture(TexRef *s, Tex *t)
{
    s->texture = t;
    s->width = t->hdr->w;
    s->height = t->hdr->h;
    s->halfWidth = s->width >> 1;
    s->halfHeight = s->height >> 1;
    s->flags = 4;
}
