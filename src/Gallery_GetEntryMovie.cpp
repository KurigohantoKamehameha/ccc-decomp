#ifdef __cplusplus
extern "C" {
#endif
void *Gallery_GetEntry();
int Gallery_CheckEntryFlags(int, void *);

int Gallery_GetEntryMovie(int arg0, int arg1, int arg2)
{
    void *temp_v0;

    temp_v0 = Gallery_GetEntry();
    if (Gallery_CheckEntryFlags(arg0, temp_v0) == 0) {
        return -1;
    }
    return (*(int *)((char *)temp_v0 + 0x10));
}

#ifdef __cplusplus
}
#endif
