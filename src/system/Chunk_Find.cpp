#include "game/chunk_funcs.h"

extern "C" {
typedef struct Blk {
    char *data;
    unsigned int size;
} Blk;

typedef struct Hdr {
    int id;
    int size;
} Hdr;

const void *Chunk_Find(void *bArg, int id)
{
    Blk *block = (Blk *)bArg;
    Blk *blk;
    unsigned int off = 0;
    char *p = block->data;
    blk = block;
    if (p) {
        do {
            Hdr *header = (Hdr *)p;
            int n;
            if (header->id == id)
                return p + 8;
            n = header->size + 8;
            off += n;
            p += n;
        } while (blk->size - 8 > off);
    }
    return 0;
}
}
