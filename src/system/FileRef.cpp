#include "game/file_ref.h"
#include "game/file_funcs.h"
#include "game/file_ref_funcs.h"

struct S1 {
    int data;
};

int FileRef_Load(int name, FileRef *fileRef, int outSize)
{
    S1 *ref = (S1 *)fileRef;
    if (name == 0) {
        return 0;
    }
    int result = (int)File_Load((const char *)name, 0, (int *)outSize, -1, 0, 0);
    ref->data = result;
    return (result != 0);
}

int FileRef_Free(FileRef *ref)
{
    int result = File_Free((void *)(*(int *)&ref->data));
    (*(int *)&ref->data) = 0;
    return result;
}

struct SetView {
    int data;
    int size;
};

void FileRef_Set(PopupDialog *popupDialog, int data, int size)
{
    SetView *dialog = (SetView *)popupDialog;
    if (dialog->data != 0) {
        return;
    }
    dialog->data = data;
    dialog->size = size;
}
