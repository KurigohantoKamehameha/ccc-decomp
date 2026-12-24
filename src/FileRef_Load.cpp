struct FileRef;
struct S1 {
    int data;
};

extern "C" int File_Load(int, int, int, int, int, int);

extern "C" int FileRef_Load(int name, FileRef *fileRef, int outSize)
{
    S1 *p1 = (S1 *)fileRef;
    if (name == 0) {
        return 0;
    }
    int result = File_Load(name, 0, outSize, -1, 0, 0);
    p1->data = result;
    return (result != 0);
}
