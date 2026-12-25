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

const void *Chunk_Find(void *blockArg, int id)
{
    Blk *block = (Blk *)blockArg;
    Blk *blk;
    unsigned int offset = 0;
    char *cursor = block->data;
    blk = block;
    if (cursor) {
        do {
            Hdr *header = (Hdr *)cursor;
            int step;
            if (header->id == id)
                return cursor + 8;
            step = header->size + 8;
            offset += step;
            cursor += step;
        } while (blk->size - 8 > offset);
    }
    return 0;
}
}
