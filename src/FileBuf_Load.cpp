#include "game/file_ref.h"
#include "game/file_buf_funcs.h"
#include "game/file_ref_funcs.h"

void FileBuf_Load(FileRef *ref, int name)
{
    if (!(ref->data != 0)) {
        FileRef_Load(name, ref, (int)((char *)&ref->size));
        ref->flags = (ref->flags | 1);
    }
}
