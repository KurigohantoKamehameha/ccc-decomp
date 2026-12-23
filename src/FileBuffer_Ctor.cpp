#include "game/file_buffer.h"
extern "C" char D_08A2D050[];
extern "C" FileBuffer* FileBuffer_Ctor(FileBuffer* h){ h->vtable = D_08A2D050; h->f0 = 0; h->f4 = 0; h->f8 = 0; h->fC = 0; h->fD = 0; h->f14 = 3; h->f10 = 0x10; return h; }
