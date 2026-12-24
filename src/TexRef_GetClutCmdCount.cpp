#include "game/tex_ref.h"
#include "game/tex_ref_funcs.h"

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

int TexRef_GetClutCmdCount(TexRef *texRef)
{
    int t = ((Tex *)texRef->texture)->hdr->type;
    if (t == 4 || t == 5 || t == 6 || t == 7)
        return 4;
    return 0;
}
