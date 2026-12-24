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
    Blk *b = (Blk *)bArg;
    Blk *blk;
    unsigned int off = 0;
    char *p = b->data;
    blk = b;
    if (p) {
        do {
            Hdr *h = (Hdr *)p;
            int n;
            if (h->id == id)
                return p + 8;
            n = h->size + 8;
            off += n;
            p += n;
        } while (blk->size - 8 > off);
    }
    return 0;
}
}
