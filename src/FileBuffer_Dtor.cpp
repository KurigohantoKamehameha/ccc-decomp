#include "game/file_buffer.h"
#include "game/funcs.h"
extern "C" char D_08A2D050[];
extern "C" void FileBuffer_Dtor(FileBuffer* h, int flag){ if (h) { h->vtable = D_08A2D050; h->data = 0; h->f4 = 0; if (flag & 1) Mem_Free(h); } }
