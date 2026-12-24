#ifdef __cplusplus
extern "C" {
#endif
int strcmp(int, int *);
extern int D_089BDB28;
extern int D_089BDB38;

int FieldObj_IsRareTreasure(int arg0)
{
    int temp_s0;

    if ((arg0 != 0) &&
        ((temp_s0 = arg0 + 0x120, (strcmp(temp_s0, &D_089BDB28) == 0)) || (strcmp(temp_s0, &D_089BDB38) == 0))) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
