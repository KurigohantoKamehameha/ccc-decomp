#include "game/addr.h"
#include "game/file_buf_funcs.h"
#include "game/file_buffer.h"
#include "game/file_ref.h"
#include "game/file_ref_funcs.h"
#include "game/mem_funcs.h"

FileRef *FileBuf_Ctor(FileRef *ref)
{
    ref->data = 0;
    ref->size = 0;
    ref->flags = 0;
    return ref;
}

void FileBuf_Dtor(Addr fileBuf, int flag)
{
    if (fileBuf == 0) {
        return;
    }
    FileBuf_Release((FileBuffer *)fileBuf);
    if ((flag & 1) == 0) {
        return;
    }
    Mem_Free((void *)fileBuf);
}

void FileBuf_Load(FileRef *ref, Addr name)
{
    if (!(ref->data != 0)) {
        FileRef_Load(name, ref, (Addr)((char *)&ref->size));
        ref->flags = (ref->flags | FILE_REF_OWNS_DATA);
    }
}

void FileBuf_Release(FileBuffer *buf)
{
    if (buf->data != 0) {
        int flags = buf->flags;
        if (flags & FILE_REF_OWNS_DATA) {
            buf->flags = flags & ~FILE_REF_OWNS_DATA;
            FileRef_Free((FileRef *)buf);
        }
    }
}
