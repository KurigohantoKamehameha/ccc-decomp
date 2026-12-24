extern "C" int DList_Remove(int);
extern "C" int Mem_Free(int);

extern "C" int AreaShape_Delete(int p0)
{
    DList_Remove((p0 + 16));
    int r1 = Mem_Free(p0);
    return r1;
}
