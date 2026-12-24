#include "game/funcs.h"
#include "game/file_ref.h"
extern "C" int FileRef_Free(FileRef* p0){ int r0 = File_Free((*(int *)&p0->data)); (*(int *)&p0->data) = 0; return r0; }
