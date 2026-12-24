#include "game/file_buffer.h"
#include "game/file_buf_funcs.h"
#include "game/file_ref_funcs.h"

void FileBuf_Release(FileBuffer *buf)
{
    if (buf->data != 0) {
        int flags = buf->flags;
        if (flags & 1) {
            buf->flags = flags & ~1;
            FileRef_Free((FileRef *)buf);
        }
    }
}
