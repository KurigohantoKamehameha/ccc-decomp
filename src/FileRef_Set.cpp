struct S1 { int f0; int f4; };
extern "C" void FileRef_Set(S1 *p0, int p1, int p2)
{
    if (p0->f0 != 0) {
        return;
    }
    p0->f0 = p1;
    p0->f4 = p2;
}
