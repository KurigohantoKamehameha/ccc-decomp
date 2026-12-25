#include "game/chunk_funcs.h"
#include "game/file_ref.h"

extern "C" {
typedef struct Hdr {
    int id;
    int size;
} Hdr;

const void *Chunk_Find(void *blockArg, int id)
{
    FileRef *block = (FileRef *)blockArg;
    FileRef *blk;
    unsigned int offset = 0;
    char *cursor = (char *)block->data;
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
