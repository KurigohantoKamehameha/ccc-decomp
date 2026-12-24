extern "C" {
int BlockHeap_GetBlockSize(int, int);

int Size_Align16OrFail(int a)
{
    return BlockHeap_GetBlockSize(a, 0x10);
}
}
