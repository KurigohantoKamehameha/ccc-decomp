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

extern "C" int TexRef_GetClutCmdCount(TexRef *s)
{
    int t = ((Tex *)s->texture)->hdr->type;
    if (t == 4 || t == 5 || t == 6 || t == 7)
        return 4;
    return 0;
}
