#include "game/ref.h"

typedef struct { REF(unsigned int) start; REF(unsigned int) stall; REF(unsigned int) current; } GuDisplayList; extern REF(GuDisplayList) D_08AF2CCC;
#define gu_list D_08AF2CCC
static inline void sendCommandi(int cmd, int argument){ *(gu_list->current++) = (cmd << 24) | argument; }
void sceGuPatchDivide(unsigned int ulevel, unsigned int vlevel){ sendCommandi(54, (vlevel << 8) | ulevel); }
