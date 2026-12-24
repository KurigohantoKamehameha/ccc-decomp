#ifdef __cplusplus
extern "C" {
#endif
int NameEntry_PrevStateRefEquals(void *arg0, void *arg1)
{
    int var_a2;

    var_a2 = 0;
    if (((*(short *)((char *)arg0 + 0xA)) == (*(short *)((char *)arg1 + 2))) &&
        ((*(short *)((char *)arg0 + 8)) == (*(short *)((char *)arg1 + 0))) &&
        ((*(int *)((char *)arg0 + 0xC)) == (*(int *)((char *)arg1 + 4)))) {
        var_a2 = 1;
    }
    return var_a2 & 0xFF;
}

#ifdef __cplusplus
}
#endif
