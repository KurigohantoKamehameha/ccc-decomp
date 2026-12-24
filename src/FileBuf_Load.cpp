#include "game/file_ref.h"

extern "C" int FileRef_Load(int, FileRef*, void*);
extern "C" void FileBuf_Load(FileRef* p0, int p1){ if (!(p0->data != 0)) { FileRef_Load(p1, p0, ((char*)p0 + 4)); p0->flags = (p0->flags | 0x1); } return; }
