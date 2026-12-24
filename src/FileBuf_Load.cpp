#include "game/file_ref.h"

extern "C" int FileRef_Load(int, FileRef *, void *);

extern "C" void FileBuf_Load(FileRef *ref, int name)
{
    if (!(ref->data != 0)) {
        FileRef_Load(name, ref, ((char *)&ref->size));
        ref->flags = (ref->flags | 1);
    }
}
