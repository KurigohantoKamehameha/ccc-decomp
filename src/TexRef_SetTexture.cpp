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

extern "C" void TexRef_SetTexture(TexRef *texRef, void *tArg)
{
    Tex *t = (Tex *)tArg;
    texRef->texture = t;
    texRef->width = t->hdr->w;
    texRef->height = t->hdr->h;
    texRef->halfWidth = texRef->width >> 1;
    texRef->halfHeight = texRef->height >> 1;
    texRef->flags = 4;
}
