#ifdef __cplusplus
extern "C" {
#endif
int strlen(int);
int strncmp(int, int, int);
extern int D_08A29650;
extern int D_08A29654;

int FieldObj_IsDoor(int arg0)
{
    int temp_s0;
    int temp_s1;
    int temp_s1_2;

    if ((arg0 != 0) &&
        ((temp_s1 = D_08A29650, temp_s0 = arg0 + 0x120, (strncmp(temp_s0, temp_s1, strlen(temp_s1)) == 0)) ||
            (temp_s1_2 = D_08A29654, (strncmp(temp_s0, temp_s1_2, strlen(temp_s1_2)) == 0)))) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
