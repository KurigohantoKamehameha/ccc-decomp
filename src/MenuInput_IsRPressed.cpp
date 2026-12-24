#ifdef __cplusplus
extern "C" {
#endif
int Se_Play(int, int *);
extern int g_Pad;

int MenuInput_IsRPressed(int arg0)
{
    int temp_s0;

    temp_s0 = (*(int *)((char *)(&g_Pad) + 0x44)) == 0;
    if ((temp_s0 != 0) && (arg0 & 0xFF)) {
        Se_Play(6, &g_Pad);
    }
    return temp_s0;
}

#ifdef __cplusplus
}
#endif
