#include "game/funcs.h"
#include "game/protos.h"
extern "C" int D_08A29788;
extern "C" void* D_08A2979C;
extern "C" void TexRef_BindImage(void*, int);
extern "C" void* Gfx_UseTexture(unsigned int id){ void* p; if (id == D_08A29788) return D_08A2979C; p = TexBank_GetImage(id); if (!p) return 0; TexRef_BindImage(p, id); D_08A2979C = p; D_08A29788 = id; return p; }
