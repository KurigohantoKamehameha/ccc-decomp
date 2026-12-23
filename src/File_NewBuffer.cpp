#include "game/file_buffer.h"
#include "game/funcs.h"
extern "C" char D_089BE770[];
extern "C" void* File_NewBuffer(FileBuffer* h, unsigned int size){ return Heap_NewOrFail(Heap_Get(h->f14), size, 3, h->f10, D_089BE770, 0x120); }
