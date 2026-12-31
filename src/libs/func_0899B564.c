#include "game/addr.h"
extern int D_08A2C490; void _sceSsSmf_atick(void); void _sceSsVoice_refresh(Addr);
int func_0899B564(int a){ if (D_08A2C490 == -1) return 0x80450001; _sceSsSmf_atick(); _sceSsVoice_refresh(a); return 0; }
