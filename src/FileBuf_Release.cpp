#include "game/file_buffer.h"

extern "C" void FileRef_Free(FileBuffer *);

extern "C" void FileBuf_Release(FileBuffer *buf)
{
    if (buf->data != 0) {
        int flags = buf->flags;
        if (flags & 1) {
            buf->flags = flags & ~1;
            FileRef_Free(buf);
        }
    }
}
