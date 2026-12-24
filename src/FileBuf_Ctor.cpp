#include "game/file_ref.h"

extern "C" FileRef* FileBuf_Ctor(FileRef* p0){ p0->data = 0; p0->size = 0; p0->flags = 0; return p0; }
