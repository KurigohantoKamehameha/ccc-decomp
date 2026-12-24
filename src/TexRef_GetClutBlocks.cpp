#include "game/tex_ref.h"

struct H { unsigned short format, count; };
struct R { int pad[3]; H* palette; };

extern "C" int TexRef_GetClutBlocks(TexRef* o){ H* h; int n; if (!(o->flags & 4)) return 0; h = ((R *)o->texture)->palette; n = h->count / 16; if (h->format == 3) n *= 2; if (n > 32) n = 32; return n; }
