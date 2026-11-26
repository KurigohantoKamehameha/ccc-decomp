/* 0x0899714C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0 -frename-registers. */
typedef struct { unsigned int* start; unsigned int* stall; unsigned int* current; } GuDisplayList; extern GuDisplayList* D_08AF2CCC;
#define gu_list D_08AF2CCC
static inline void sendCommandi(int cmd, int argument){ *(gu_list->current++) = (cmd << 24) | argument; }
void sceGuTexFilter(int min, int mag){ sendCommandi(198, (mag << 8) | min); }
