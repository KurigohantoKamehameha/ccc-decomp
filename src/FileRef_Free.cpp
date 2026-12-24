#include "game/funcs.h"
#include "game/file_ref.h"

extern "C" int FileRef_Free(FileRef *ref)
{
    int result = File_Free((*(int *)&ref->data));
    (*(int *)&ref->data) = 0;
    return result;
}
