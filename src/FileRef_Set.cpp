struct PopupDialog;
struct S1 {
    int data;
    int size;
};

extern "C" void FileRef_Set(PopupDialog *popupDialog, int p1, int p2)
{
    S1 *p0 = (S1 *)popupDialog;
    if (p0->data != 0) {
        return;
    }
    p0->data = p1;
    p0->size = p2;
}
