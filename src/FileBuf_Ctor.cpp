#include "game/file_ref.h"
#include "game/file_buf_funcs.h"

FileRef *FileBuf_Ctor(FileRef *ref)
{
    ref->data = 0;
    ref->size = 0;
    ref->flags = 0;
    return ref;
}
