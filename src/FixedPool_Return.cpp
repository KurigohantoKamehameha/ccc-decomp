#include "game/funcs.h"
#include "game/protos.h"
struct FileTask;

extern "C" void FixedPool_Return(char *a, FileTask *fileTask)
{
    char *b = (char *)fileTask;
    char *c = b - 12;
    DList_InsertBefore(a + 8, c);
}
