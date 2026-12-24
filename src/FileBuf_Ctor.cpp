#include "game/file_ref.h"

extern "C" FileRef *FileBuf_Ctor(FileRef *ref)
{
    ref->data = 0;
    ref->size = 0;
    ref->flags = 0;
    return ref;
}
