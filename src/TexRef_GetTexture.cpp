#include "game/tex_ref.h"

struct TexHdr { unsigned short type; unsigned short x; unsigned short w; unsigned short h; };
struct Tex { int a, b; TexHdr* hdr; };

extern "C" Tex* TexRef_GetTexture(TexRef* s){ return ((Tex *)s->texture); }
