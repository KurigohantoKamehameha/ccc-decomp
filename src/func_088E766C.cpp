#include "game/funcs.h"
#include "game/protos.h"
extern "C" int D_08A29788;
extern "C" void* D_08A2979C;
extern "C" void func_088F0CC8(void*, int);
extern "C" void* func_088E766C(unsigned int id){ void* p; if (id == D_08A29788) return D_08A2979C; p = TexBank_GetImage(id); if (!p) return 0; func_088F0CC8(p, id); D_08A2979C = p; D_08A29788 = id; return p; }
