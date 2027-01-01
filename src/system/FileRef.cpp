#include "game/addr.h"
#include "game/file_ref.h"
#include "game/file_funcs.h"
#include "game/file_ref_funcs.h"

int FileRef_Load(Addr name, FileRef *fileRef, Addr outSize)
{
    if (name == 0) {
        return 0;
    }
    Addr result = (Addr)File_Load((const char *)name, 0, (int *)outSize, -1, 0, 0);
    fileRef->data = (void *)result;
    return (result != 0);
}

int FileRef_Free(FileRef *ref)
{
    int result = File_Free((void *)AS_POINTER(*(int *)&ref->data));
    (*(int *)&ref->data) = 0;
    return result;
}

struct SetView {
    int data;
    int size;
};

void FileRef_Set(PopupDialog *popupDialog, Addr data, int size)
{
    SetView *dialog = (SetView *)popupDialog;
    if (dialog->data != 0) {
        return;
    }
    dialog->data = data;
    dialog->size = size;
}
