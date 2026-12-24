#include "game/file_ref.h"
#include "game/file_funcs.h"
#include "game/file_ref_funcs.h"

int FileRef_Free(FileRef *ref)
{
    int result = File_Free((void *)(*(int *)&ref->data));
    (*(int *)&ref->data) = 0;
    return result;
}
