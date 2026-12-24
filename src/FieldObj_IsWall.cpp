#ifdef __cplusplus
extern "C" {
#endif
int strcmp(int, int *);
int strlen(int);
int strncmp(int, int, int);
extern int D_089BDAC4;
extern int D_089BDAD0;
extern int D_08A2965C;
extern int D_08A29660;
extern int D_08A29664;

int FieldObj_IsWall(int arg0)
{
    int temp_s0;
    int temp_s1;
    int temp_s1_2;
    int temp_s1_3;

    if ((arg0 != 0) &&
        ((temp_s1 = D_08A2965C, temp_s0 = arg0 + 0x120, (strncmp(temp_s0, temp_s1, strlen(temp_s1)) == 0)) ||
            (temp_s1_2 = D_08A29660, (strncmp(temp_s0, temp_s1_2, strlen(temp_s1_2)) == 0)) ||
            (temp_s1_3 = D_08A29664, (strncmp(temp_s0, temp_s1_3, strlen(temp_s1_3)) == 0)) ||
            (strcmp(temp_s0, &D_089BDAC4) == 0) || (strcmp(temp_s0, &D_089BDAD0) == 0))) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
