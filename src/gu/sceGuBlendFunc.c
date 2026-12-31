#include "game/ref.h"

typedef struct GuCtx { REF(unsigned int) start; REF(unsigned int) stall; REF(unsigned int) current; char tail[0x200]; } GuCtx; extern REF(GuCtx) D_08AF2CCC;
#define gu D_08AF2CCC
static inline void sendCommandi(int cmd, int argument){ *(gu->current++) = (cmd << 24) | argument; }
static inline void sendCommandf(int cmd, float argument){ union { float f; unsigned int i; } t; t.f = argument; sendCommandi(cmd, t.i >> 8); }
void sceGuBlendFunc(int op, int src, int dest, unsigned int srcfix, unsigned int destfix){ sendCommandi(223, ((op << 8) | (dest << 4)) | src); sendCommandi(224, srcfix & 0xffffff); sendCommandi(225, destfix & 0xffffff); }
