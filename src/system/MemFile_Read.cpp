#include "game/libc_funcs.h"
#include "game/mem_file_funcs.h"

extern "C" {
unsigned int MemFile_Read(int data, unsigned int fileSize, unsigned char *dst, int offset, unsigned int size)
{
    unsigned int new_var;
    void *src;
    if (data == 0) {
        return 0;
    }
    src = (void *)(data + offset);
    if (fileSize < (offset + size)) {
        new_var = fileSize;
        size = size - ((offset + size) - new_var);
    }
    memcpy(dst, src, size);
    return size;
}
}
