#include "game/file_funcs.h"
#include "game/file_ref_funcs.h"

struct S1 {
    int data;
};

int FileRef_Load(int name, FileRef *fileRef, int outSize)
{
    S1 *p1 = (S1 *)fileRef;
    if (name == 0) {
        return 0;
    }
    int result = (int)File_Load((const char *)name, 0, (int *)outSize, -1, 0, 0);
    p1->data = result;
    return (result != 0);
}
