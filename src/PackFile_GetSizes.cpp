struct ResTableEntry;
extern "C" unsigned int *PackFile_GetSizes(ResTableEntry *resTableEntry)
{
    unsigned int **pp = (unsigned int **)resTableEntry;
    return *pp + 1;
}
