#include "game/file_buffer.h"
extern "C" char D_08A2D050[];
extern "C" FileBuffer* FileBuffer_Ctor(FileBuffer* h){ h->vtable = D_08A2D050; h->data = 0; h->f4 = 0; h->flags = 0; h->fC = 0; h->fD = 0; h->heapId = 3; h->alignment = 0x10; return h; }
