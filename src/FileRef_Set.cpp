struct S1 {
    int data;
    int size;
};

extern "C" void FileRef_Set(S1 *p0, int p1, int p2)
{
    if (p0->data != 0) {
        return;
    }
    p0->data = p1;
    p0->size = p2;
}
