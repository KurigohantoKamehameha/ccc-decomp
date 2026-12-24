#ifdef __cplusplus
extern "C" {
#endif
int InfoMatrix_GetIdEntryState(signed char *, int, int);
int InfoMatPop_IndexToId(int);

int InfoMatrix_GetEntryState(signed char *arg0, int sub)
{
    if ((sub < 0) || (sub >= 3)) {
        return 0x30;
    }
    return InfoMatrix_GetIdEntryState(arg0, InfoMatPop_IndexToId((*(int *)((char *)arg0 + 0x1224))), sub);
}

#ifdef __cplusplus
}
#endif
