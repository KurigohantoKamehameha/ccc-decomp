#include "game/ref.h"
#include "game/addr.h"

typedef struct GuCtx { REF(unsigned int) start; REF(unsigned int) stall; REF(unsigned int) current; char tail[0x200]; } GuCtx; extern REF(GuCtx) D_08AF2CCC;
#define gu D_08AF2CCC
static inline void sendCommandi(int cmd, Addr argument){ *(gu->current++) = (cmd << 24) | argument; }
static inline void sendCommandf(int cmd, float argument){ union { float f; unsigned int i; } t; t.f = argument; sendCommandi(cmd, t.i >> 8); }
void sceGuClutLoad(int num_blocks, const void* cbp){ sendCommandi(177, ((((UAddr)cbp) >> 24) & 0xf) << 16); sendCommandi(176, ((UAddr)cbp) & 0xffffff); sendCommandi(196, num_blocks); }
