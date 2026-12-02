typedef struct { unsigned int* start; unsigned int* stall; unsigned int* current; } GuDisplayList; extern GuDisplayList* D_08AF2CCC;
#define gu_list D_08AF2CCC
static inline void sendCommandi(int cmd, int argument){ *(gu_list->current++) = (cmd << 24) | argument; }
void sceGuPatchDivide(unsigned int ulevel, unsigned int vlevel){ sendCommandi(54, (vlevel << 8) | ulevel); }
