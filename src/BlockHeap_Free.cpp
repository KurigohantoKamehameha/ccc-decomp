#ifdef __cplusplus
extern "C" {
#endif
int memset(int, int, int);
extern unsigned char D_08A29A00;

void BlockHeap_Free(void *arg0, void *arg1)
{
    void *temp_a0;
    void *temp_a1;
    void *var_a0;
    void *var_s1;

    var_s1 = (arg1 - (*(signed char *)((char *)arg1 + -4))) - 0x58;
    (*(int *)((char *)var_s1 + 0x48)) = 0;
    (*(int *)((char *)arg0 + 8)) = (int)((*(int *)((char *)arg0 + 8)) + (*(int *)((char *)var_s1 + 0x10)));
    if (D_08A29A00 == 1) {
        memset(arg1, 0xCD, (*(int *)((char *)var_s1 + 0x10)) - (arg1 - var_s1));
    }
    temp_a1 = (*(void **)((char *)var_s1 + 0x50));
    var_a0 = (*(void **)((char *)var_s1 + 0x4C));
    if (!((*(unsigned char *)((char *)temp_a1 + 0x15)) & 1)) {
        (*(void **)((char *)var_a0 + 0x50)) = temp_a1;
        (*(void **)((char *)temp_a1 + 0x4C)) = (void *)(*(void **)((char *)var_s1 + 0x4C));
        temp_a0 = (*(void **)((char *)var_s1 + 0x50));
        (*(int *)((char *)temp_a0 + 0x10)) =
            (int)((*(int *)((char *)temp_a0 + 0x10)) + (*(int *)((char *)var_s1 + 0x10)));
        var_s1 = (*(void **)((char *)var_s1 + 0x50));
        var_a0 = (*(void **)((char *)var_s1 + 0x4C));
    }
    if (!((*(unsigned char *)((char *)var_a0 + 0x15)) & 1)) {
        (*(void **)((char *)((*(void **)((char *)var_a0 + 0x4C))) + 0x50)) = var_s1;
        (*(int *)((char *)var_s1 + 0x10)) =
            (int)((*(int *)((char *)var_s1 + 0x10)) + (*(int *)((char *)((*(void **)((char *)var_s1 + 0x4C))) + 0x10)));
        (*(void **)((char *)var_s1 + 0x4C)) =
            (void *)(*(void **)((char *)((*(void **)((char *)var_s1 + 0x4C))) + 0x4C));
    }
    if (!((*(unsigned char *)((char *)var_s1 + 0x15)) & 2)) {
        (*(int *)((char *)arg0 + 0x60)) = (int)(*(int *)((char *)var_s1 + 0x50));
    }
    (*(unsigned char *)((char *)var_s1 + 0x15)) = 0U;
}

#ifdef __cplusplus
}
#endif
