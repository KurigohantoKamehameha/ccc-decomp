#include "game/tex_ref.h"

struct H { unsigned short h0, h2; };
struct R { int pad[3]; H* fC; };

extern "C" int TexRef_GetClutBlocks(TexRef* o){ H* h; int n; if (!(o->flags & 4)) return 0; h = ((R *)o->texture)->fC; n = h->h2 / 16; if (h->h0 == 3) n *= 2; if (n > 32) n = 32; return n; }
